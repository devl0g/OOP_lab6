#include "window.hpp"
#include "ooplab/dto.hpp"
#include <atomic>
#include <csignal>
#include <cstddef>
#include <cstdint>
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
#include <unistd.h>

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
  if (series == nullptr) return;
  if (!series->points().empty()) {
    auto points { series->points() };
    int32_t min_x { static_cast<int32_t>(points[0].x()) };
    int32_t min_y { static_cast<int32_t>(points[0].y()) };
    int32_t max_x { static_cast<int32_t>(points[0].x()) };
    int32_t max_y { static_cast<int32_t>(points[0].y()) };
    for (const auto point : points) {
      int32_t x { static_cast<int32_t>(point.x()) };
      int32_t y { static_cast<int32_t>(point.y()) };
      if (x > max_x) max_x = x;
      if (y > max_y) max_y = y;
      if (x < min_x) min_x = x;
      if (y < min_y) min_y = y;
    }

    x_axis.setMin(min_x - 3);
    x_axis.setMax(max_x + 3);
    y_axis.setMin(min_y - 3);
    y_axis.setMax(max_y + 3);
  }

  graph.update();
}

void ChartWindow::load_frame() {
  if (in_data_addr->count == 0) {
    fill_chart();
    return;
  }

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
  }

  if (in_data_addr->op == 0) {
    series->clear();
  }

  if (in_data_addr->count != 0) {
    for (size_t i { 0 }; i < in_data_addr->count; ++i) {
      series->append(QPointF(in_data_addr->points[i].x, in_data_addr->points[i].y));
    }
  }

  auto ppid { getppid() };
  std::atomic_signal_fence(std::memory_order::acq_rel);
  kill(ppid, SIGUSR1);
}
