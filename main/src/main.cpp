#include "ooplab/dto.hpp"
#include "ooplab/shared_memory.hpp"
#include "popup.hpp"
#include <QApplication>
#include <QLabel>

int main(int argc, char *argv[]) {
  ooplab::WriteSharedMemory<ooplab::GraphGeneratorInput> ipc_memory(".shmfd");
  if (!ipc_memory.load()) {
    return 2;
  }

  QApplication app(argc, argv);

  PromptPopup popup;
  popup.set_data_callback([](ooplab::GraphGeneratorInput data) {
  });

  return popup.exec();
}

