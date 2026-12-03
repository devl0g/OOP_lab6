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

  auto mem_addr { ipc_memory.get() };
  if (mem_addr == nullptr) {
    return 3;
  }

  QApplication app(argc, argv);

  PromptPopup popup;
  popup.set_data_callback([mem_addr](ooplab::GraphGeneratorInput data) {
    *mem_addr = data;
  });

  return popup.exec();
}

