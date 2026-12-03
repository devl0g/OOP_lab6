#include "window.hpp"
#include "ooplab/dto.hpp"
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <qboxlayout.h>
#include <qgraphstheme.h>
#include <qguiapplication.h>
#include <qlineseries.h>
#include <qnamespace.h>
#include <qpushbutton.h>
#include <qvalueaxis.h>
#include <qwindowdefs.h>
#include <QClipboard>
#include <QtGraphs/QLineSeries>
#include <QQuickItem>

void ChartWindow::adjust_window() {
  setWindowTitle("Charts Window");
}

void ChartWindow::init_ui() {
  QWidget* central = new QWidget(this);
  setCentralWidget(central);
  QVBoxLayout* layout { new QVBoxLayout(central) };

  QPushButton* update_button { new QPushButton(this) };
  update_button->setText("Оновити дані");

  auto theme = new QGraphsTheme(&graph);
  theme->setTheme(QGraphsTheme::Theme::BlueSeries);
  theme->setLabelBorderVisible(true);
  theme->setLabelBackgroundVisible(true);

  graph.setResizeMode(QQuickWidget::SizeRootObjectToView);
  graph.resize(1280, 720);
  graph.setInitialProperties({
    {"theme", QVariant::fromValue(theme) },
    {"axisX", QVariant::fromValue(&x_axis)},
    {"axisY", QVariant::fromValue(&y_axis)}
  });
  graph.loadFromModule("QtGraphs", "GraphsView");

  layout->addWidget(&graph);
  layout->addWidget(update_button);

  connect(update_button, &QPushButton::clicked, this, &ChartWindow::update_chart);
}

void ChartWindow::update_chart(bool checked) {
  fill_chart();
}

void ChartWindow::fill_chart() {
  auto clipboard { QGuiApplication::clipboard() };
  const auto clipboard_text { clipboard->text() };
  const auto output { ooplab::deserialize_generator_output(clipboard_text.toStdString()) };

  QObject *root = graph.rootObject();

  if (!series) {
    series = new QLineSeries(this);
    series->setWidth(4);

    bool ok = QMetaObject::invokeMethod(
      root, "addSeries", Q_ARG(QObject*, series)
    );
    if (!ok) {
      qWarning("Failed to invoke addSeries on GraphsView");
    }
  } else {
    series->clear();
  }

  if (!output.points.empty()) {
    int32_t min_x { output.points[0].x };
    int32_t min_y { output.points[0].y };
    int32_t max_x { output.points[0].x };
    int32_t max_y { output.points[0].y };
    for (const auto point : output.points) {
      if (point.x > max_x) max_x = point.x;
      if (point.y > max_y) max_y = point.y;
      if (point.x < min_x) min_x = point.x;
      if (point.y < min_y) min_y = point.y;
      series->append(QPointF(point.x, point.y));
    }

    x_axis.setMin(min_x - 3);
    x_axis.setMax(max_x + 3);
    y_axis.setMin(min_y - 3);
    y_axis.setMax(max_y + 3);
  }

  graph.update();
}
