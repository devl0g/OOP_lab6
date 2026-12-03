#include <csignal>
#include <qapplication.h>
#include "ooplab/shared_memory.hpp"
#include "ooplab/dto.hpp"
#include "window.hpp"

static GeneratorWindow* sig_window_processor { nullptr };

static void sig_usr_signal_handler(int) {
  sig_window_processor->update_table();
}

int main(int argc, char *argv[]) {
  struct sigaction action = { 0 };
  action.sa_handler = sig_usr_signal_handler;
  if (sigaction(SIGUSR2, &action, nullptr) == -1) {
    return 2;
  }

  ooplab::ReadOnlySharedMemory<ooplab::GraphGeneratorInput> ipc_memory(".shmfd");
  if (!ipc_memory.load()) {
    return 3;
  }

  auto mem_addr { ipc_memory.get() };
  if (mem_addr == nullptr) {
    return 4;
  }

  QApplication app(argc, argv);

  GeneratorWindow window(mem_addr);
  sig_window_processor = &window;
  window.show();

  return app.exec();
}
