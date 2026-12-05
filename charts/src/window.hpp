#ifndef _EXE_CHARTS_HEADER_WINDOW_HPP_
#define _EXE_CHARTS_HEADER_WINDOW_HPP_

#include "ooplab/dto.hpp"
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
  ChartWindow(
    const ooplab::PointsFraming* in_data_addr,
    QWidget* parent = nullptr
  )
    : in_data_addr(in_data_addr)
    , QMainWindow(parent)
  {
    adjust_window();
    init_ui();
  }
  ~ChartWindow() = default;
  ChartWindow(const QWindow& another) = delete;
  ChartWindow& operator=(const ChartWindow& another) = delete;
  const ooplab::PointsFraming* in_data_addr;
  void load_frame();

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
