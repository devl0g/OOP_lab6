#ifndef _EXE_GENERATOR_HEADER_WINDOW_HPP_
#define _EXE_GENERATOR_HEADER_WINDOW_HPP_

#include "ooplab/dto.hpp"
#include <QMainWindow>
#include <QLineEdit>
#include <QSpinBox>
#include <QTableWidget>

class GeneratorWindow : public QMainWindow {
public:
  GeneratorWindow(
    const ooplab::GraphGeneratorInput* in_data_addr,
    ooplab::PointsFraming* out_data_addr,
    QWidget* parent = nullptr
  )
    : in_data_addr(in_data_addr)
    , out_data_addr(out_data_addr)
    , QMainWindow(parent)
  {
    adjust_window();
    init_ui();
    fill_table();
  }
  ~GeneratorWindow() = default;
  GeneratorWindow(const QWindow& another) = delete;
  GeneratorWindow& operator=(const GeneratorWindow& another) = delete;

  ooplab::PointsFraming* out_data_addr { nullptr };
  size_t frame_cursor { 0 };
  ooplab::GraphGeneratorOutput generator_output {};

  void send_frame();

public slots:
  void charts_clicked(bool checked = false);
  void update_table(bool checked = false);

private:
  void adjust_window();
  void init_ui();
  void fill_table();

  int chart_pid { -1 };
  void spawn_charts();

  const ooplab::GraphGeneratorInput* in_data_addr { nullptr };
  QTableWidget table;
};

#endif
