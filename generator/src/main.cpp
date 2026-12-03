#include <iostream>
#include <qapplication.h>
#include "ooplab/shared_memory.hpp"
#include "ooplab/dto.hpp"
#include "window.hpp"

int main(int argc, char *argv[]) {
  ooplab::ReadOnlySharedMemory<ooplab::GraphGeneratorInput> ipc_memory(".shmfd");
  if (!ipc_memory.load()) {
    return 2;
  }

  auto mem_addr { ipc_memory.get() };
  if (mem_addr == nullptr) {
    return 3;
  }

  QApplication app(argc, argv);

  GeneratorWindow window(mem_addr);
  window.show();

  return app.exec();
}
