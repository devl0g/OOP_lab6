#ifndef _EXE_CHARTS_HEADER_WINDOW_HPP_
#define _EXE_CHARTS_HEADER_WINDOW_HPP_

#include <QMainWindow>
#include <QLineEdit>
#include <QSpinBox>
#include <QTableWidget>
#include <QQuickWidget>
#include <qabstractaxis.h>
#include <qlineseries.h>
#include <qvalueaxis.h>

class ChartWindow : public QMainWindow {
public:
  ChartWindow(QWidget* parent = nullptr)
    : QMainWindow(parent)
  {
    adjust_window();
    init_ui();
    fill_chart();
  }
  ~ChartWindow() = default;
  ChartWindow(const QWindow& another) = delete;
  ChartWindow& operator=(const ChartWindow& another) = delete;

public slots:
  void update_chart(bool checked = false);

private:
  void adjust_window();
  void init_ui();
  void fill_chart();

  QValueAxis x_axis;
  QValueAxis y_axis;
  QLineSeries* series { nullptr };
  QQuickWidget graph;
};

#endif
