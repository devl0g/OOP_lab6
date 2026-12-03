#include "popup.hpp"
#include "ooplab/dto.hpp"
#include "ooplab/exec_program.hpp"
#include <QLineEdit>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QIntValidator>
#include <QPushButton>
#include <QMessageBox>
#include <cerrno>
#include <csignal>
#include <cstddef>
#include <cstdlib>

void PromptPopup::adjust_window() {
  setWindowTitle("Введіть дані");
  setModal(false);
}

void PromptPopup::init_ui() {
  QVBoxLayout* box_layout { new QVBoxLayout(this) };

  QPushButton* send_button { new QPushButton(this) };

  n_points_edit.setMinimum(1);
  n_points_edit.setMaximum(100'000);
  n_points_edit.setWhatsThis("nPoints");
  x_min_edit.setPlaceholderText("xMin");
  y_min_edit.setPlaceholderText("yMin");
  x_max_edit.setPlaceholderText("xMax");
  y_max_edit.setPlaceholderText("yMax");
  send_button->setText("Відправити");

  auto coordValueValidator { new QIntValidator(this) };
  coordValueValidator->setBottom(-100'000);
  coordValueValidator->setTop(100'000);
  x_min_edit.setValidator(coordValueValidator);
  y_min_edit.setValidator(coordValueValidator);
  x_max_edit.setValidator(coordValueValidator);
  y_max_edit.setValidator(coordValueValidator);

  QHBoxLayout* buttons_open_layout { new QHBoxLayout(this) };
  QPushButton* generator_button { new QPushButton(this) };
  QPushButton* charts_button { new QPushButton(this) };
  generator_button->setText("Object2");
  charts_button->setText("Object3");
  buttons_open_layout->addWidget(generator_button);
  buttons_open_layout->addWidget(charts_button);

  box_layout->addLayout(buttons_open_layout);
  box_layout->addWidget(&n_points_edit);
  box_layout->addWidget(&x_min_edit);
  box_layout->addWidget(&y_min_edit);
  box_layout->addWidget(&x_max_edit);
  box_layout->addWidget(&y_max_edit);
  box_layout->addWidget(send_button, 0, Qt::AlignmentFlag::AlignHCenter);

  window()->setFixedSize(window()->sizeHint());

  connect(send_button, &QPushButton::clicked, this, &PromptPopup::send_clicked);
  connect(generator_button, &QPushButton::clicked, this, &PromptPopup::generator_clicked);
  connect(charts_button, &QPushButton::clicked, this, &PromptPopup::charts_clicked);
}

void PromptPopup::send_clicked(bool checked) {
  bool a { false };
  bool b { false };
  bool c { false };
  bool d { false };

  ooplab::GraphGeneratorInput data {
    .n_point = static_cast<size_t>(this->n_points_edit.value()),
    .x_min = this->x_min_edit.text().toInt(&a),
    .y_min = this->y_min_edit.text().toInt(&b),
    .x_max = this->x_max_edit.text().toInt(&c),
    .y_max = this->y_max_edit.text().toInt(&d)
  };

  if (!a || !b || !c || !d) {
    QMessageBox::critical(this, "Error", "Введіть числа!");
    return;
  }

  if (data.x_min >= data.x_max || data.y_min > data.y_max) {
    QMessageBox::critical(this, "Error", "Неможливі значення");
    return;
  }

  this->data_callback(data);

  for (size_t i { generator_pids.size() }; i > 0; --i) {
    const auto child_pid { generator_pids[i - 1] };
    if (kill(child_pid, SIGUSR2) == -1 && errno == ESRCH) {
      generator_pids.erase(generator_pids.begin() + i - 1);
    }
  }
}

void PromptPopup::generator_clicked(bool checked) {
  generator_pids.push_back(ooplab::run_program(ooplab::Program::GENERATOR));
}

void PromptPopup::charts_clicked(bool checked) {
  ooplab::run_program(ooplab::Program::CHARTS);
}

