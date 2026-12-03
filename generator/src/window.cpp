#include "window.hpp"
#include "ooplab/dto.hpp"
#include <cstddef>
#include <cstdint>
#include <qboxlayout.h>
#include <qguiapplication.h>
#include <qnamespace.h>
#include <qpushbutton.h>
#include <qwindowdefs.h>
#include <QClipboard>

void GeneratorWindow::adjust_window() {
  setWindowTitle("Generator Window");
}

void GeneratorWindow::init_ui() {
  QWidget* central = new QWidget(this);
  setCentralWidget(central);
  QVBoxLayout* layout { new QVBoxLayout(central) };

  QPushButton* update_button { new QPushButton(this) };
  update_button->setText("Оновити дані");

  layout->addWidget(&table, 1);
  layout->addWidget(update_button);

  connect(update_button, &QPushButton::clicked, this, &GeneratorWindow::update_table);
}

void GeneratorWindow::update_table(bool checked) {
  fill_table();
}

void GeneratorWindow::fill_table() {
  const auto width { data_addr->x_max - data_addr->x_min };
  const auto height { data_addr->y_max - data_addr->y_min };
  const auto points_count { data_addr->n_point };

  ooplab::GraphGeneratorOutput generator_output {};

  table.clear();
  table.setColumnCount(data_addr->n_point);
  table.setRowCount(2);
  table.setVerticalHeaderLabels({ "x", "y" });

  if (points_count == 1) {
    ooplab::Point point {
      .x = (data_addr->x_min + data_addr->x_max) / 2,
      .y = (data_addr->y_min + data_addr->y_max) / 2
    };
    table.setItem(0, 0, new QTableWidgetItem(QString::number(point.x)));
    table.setItem(1, 0, new QTableWidgetItem(QString::number(point.y)));
    generator_output.points.push_back(point);
  } else {
    for (size_t point_index { 0 }; point_index < points_count; ++point_index) {
      ooplab::Point point {
        .x = data_addr->x_min + static_cast<int32_t>(point_index) * width / (static_cast<int32_t>(points_count) - 1),
        .y = data_addr->y_min + static_cast<int32_t>(point_index) * height / (static_cast<int32_t>(points_count) - 1)
      };

      table.setItem(0, point_index, new QTableWidgetItem(QString::number(point.x)));
      table.setItem(1, point_index, new QTableWidgetItem(QString::number(point.y)));
    generator_output.points.push_back(point);
    }
  }

  const auto text { ooplab::serialize_generator_output(std::move(generator_output)) };
  QClipboard *clipboard { QGuiApplication::clipboard() };
  clipboard->setText(tr(text.c_str()));

  table.update();
}
