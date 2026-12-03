#ifndef _EXE_MAIN_HEADER_POPUP_HPP_
#define _EXE_MAIN_HEADER_POPUP_HPP_

#include "ooplab/dto.hpp"
#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <functional>
#include <vector>

using DataCallbackType = std::function<void(ooplab::GraphGeneratorInput data)>;

class PromptPopup : public QDialog {
public:
  PromptPopup(QWidget* parent = nullptr) : QDialog(parent) {
    adjust_window();
    init_ui();
  }
  ~PromptPopup() = default;
  PromptPopup(const PromptPopup& another) = delete;
  PromptPopup& operator=(const PromptPopup& another) = delete;

  void set_data_callback(DataCallbackType new_callback) {
    this->data_callback = new_callback;
  }

public slots:
  void send_clicked(bool checked = false);
  void generator_clicked(bool checked = false);
  void charts_clicked(bool checked = false);

private:
  void adjust_window();
  void init_ui();

  DataCallbackType data_callback { [](auto d) {} };
  std::vector<int> generator_pids;

  QSpinBox n_points_edit;
  QLineEdit x_min_edit;
  QLineEdit y_min_edit;
  QLineEdit x_max_edit;
  QLineEdit y_max_edit;
};

#endif
