#include "window.hpp"
#include "ooplab/dto.hpp"
#include "ooplab/exec_program.hpp"
#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <qboxlayout.h>
#include <qguiapplication.h>
#include <qnamespace.h>
#include <qpushbutton.h>
#include <qwindowdefs.h>
#include <sys/wait.h>
#include <QClipboard>

void GeneratorWindow::adjust_window() {
  setWindowTitle("Generator Window");
}

void GeneratorWindow::init_ui() {
  QWidget* central = new QWidget(this);
  setCentralWidget(central);
  QVBoxLayout* layout { new QVBoxLayout(central) };

  QPushButton* charts_button { new QPushButton(this) };
  charts_button->setText("Object3");

  QPushButton* update_button { new QPushButton(this) };
  update_button->setText("Оновити дані");

  layout->addWidget(charts_button);
  layout->addWidget(&table, 1);
  layout->addWidget(update_button);

  connect(charts_button, &QPushButton::clicked, this, &GeneratorWindow::charts_clicked);
  connect(update_button, &QPushButton::clicked, this, &GeneratorWindow::update_table);
}

void GeneratorWindow::update_table(bool checked) {
  fill_table();
}

void GeneratorWindow::fill_table() {
  const auto width { in_data_addr->x_max - in_data_addr->x_min };
  const auto height { in_data_addr->y_max - in_data_addr->y_min };
  const auto points_count { in_data_addr->n_point };

  generator_output.points.clear();
  table.clear();
  table.setColumnCount(in_data_addr->n_point);
  table.setRowCount(2);
  table.setVerticalHeaderLabels({ "x", "y" });

  if (points_count == 1) {
    ooplab::Point point {
      .x = (in_data_addr->x_min + in_data_addr->x_max) / 2,
      .y = (in_data_addr->y_min + in_data_addr->y_max) / 2
    };
    table.setItem(0, 0, new QTableWidgetItem(QString::number(point.x)));
    table.setItem(1, 0, new QTableWidgetItem(QString::number(point.y)));
    generator_output.points.push_back(point);
  } else {
    for (size_t point_index { 0 }; point_index < points_count; ++point_index) {
      ooplab::Point point {
        .x = in_data_addr->x_min + static_cast<int32_t>(point_index) * width / (static_cast<int32_t>(points_count) - 1),
        .y = in_data_addr->y_min + static_cast<int32_t>(point_index) * height / (static_cast<int32_t>(points_count) - 1)
      };

      table.setItem(0, point_index, new QTableWidgetItem(QString::number(point.x)));
      table.setItem(1, point_index, new QTableWidgetItem(QString::number(point.y)));
      generator_output.points.push_back(point);
    }
  }

  table.update();

  frame_cursor = 0;
  send_frame();
}

void GeneratorWindow::charts_clicked(bool checked) {
  spawn_charts();
}

void GeneratorWindow::spawn_charts() {
  if (chart_pid == -1) {
    chart_pid = ooplab::run_program(ooplab::Program::CHARTS);
  } else {
    int status;
    pid_t result = waitpid(chart_pid, &status, WNOHANG);

    if (result == chart_pid) {
      chart_pid = ooplab::run_program(ooplab::Program::CHARTS);
    } else if (result == -1) {
        if (errno == ECHILD) {
          chart_pid = ooplab::run_program(ooplab::Program::CHARTS);
        }
    }
  }
}

void GeneratorWindow::send_frame() {
  if (chart_pid == -1) {
    spawn_charts();
    frame_cursor = 0;
    return;
  }

  if (frame_cursor == 0) {
    out_data_addr->op = 0;
  } else {
    if (++out_data_addr->op == 0) out_data_addr->op = 1;
  }

  const auto points_count { generator_output.points.size() };
  if (frame_cursor >= points_count) {
    out_data_addr->count = 0;
  } else {
    const auto count = std::min(points_count - frame_cursor, 255ul);
    out_data_addr->count = count;
    for (size_t point_index { frame_cursor }; point_index < frame_cursor + count; ++point_index) {
      out_data_addr->points[point_index] = generator_output.points[point_index];
    }

    frame_cursor += count;
  }

  std::atomic_signal_fence(std::memory_order_acq_rel);

  if (kill(chart_pid, SIGUSR2) == -1 && errno == ESRCH) {
    chart_pid = -1;
  }
}
