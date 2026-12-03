#ifndef _EXE_GENERATOR_HEADER_WINDOW_HPP_
#define _EXE_GENERATOR_HEADER_WINDOW_HPP_

#include "ooplab/dto.hpp"
#include <QMainWindow>
#include <QLineEdit>
#include <QSpinBox>
#include <QTableWidget>

class GeneratorWindow : public QMainWindow {
public:
  GeneratorWindow(const ooplab::GraphGeneratorInput* data_addr, QWidget* parent = nullptr)
    : data_addr(data_addr)
    , QMainWindow(parent)
  {
    adjust_window();
    init_ui();
    fill_table();
  }
  ~GeneratorWindow() = default;
  GeneratorWindow(const QWindow& another) = delete;
  GeneratorWindow& operator=(const GeneratorWindow& another) = delete;

public slots:
  void update_table(bool checked = false);

private:
  void adjust_window();
  void init_ui();
  void fill_table();

  const ooplab::GraphGeneratorInput* data_addr { nullptr };
  QTableWidget table;
};

#endif
