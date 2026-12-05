#include <csignal>
#include <qapplication.h>
#include "ooplab/shared_memory.hpp"
#include "ooplab/dto.hpp"
#include "window.hpp"

static GeneratorWindow* sig_window_processor { nullptr };

static void sig_usr1_signal_handler(int) {
  if (sig_window_processor != nullptr) {
    sig_window_processor->send_frame();
  }
}

static void sig_usr2_signal_handler(int) {
  if (sig_window_processor != nullptr) {
    sig_window_processor->update_table();
  }
}

int main(int argc, char *argv[]) {
  struct sigaction action1 = { 0 };
  action1.sa_handler = sig_usr1_signal_handler;
  if (sigaction(SIGUSR1, &action1, nullptr) == -1) {
    return 2;
  }

  struct sigaction action2 = { 0 };
  action2.sa_handler = sig_usr2_signal_handler;
  if (sigaction(SIGUSR2, &action2, nullptr) == -1) {
    return 2;
  }

  ooplab::ReadOnlySharedMemory<ooplab::GraphGeneratorInput> ipc_memory(".shmfd");
  if (!ipc_memory.load()) {
    return 3;
  }

  ooplab::WriteSharedMemory<ooplab::PointsFraming> ipc_memory2(".shmfd2");
  if (!ipc_memory2.load()) {
    return 4;
  }

  auto mem_addr { ipc_memory.get() };
  if (mem_addr == nullptr) {
    return 5;
  }

  auto mem_addr2 { ipc_memory2.get() };
  if (mem_addr2 == nullptr) {
    return 6;
  }

  QApplication app(argc, argv);

  GeneratorWindow window(mem_addr, mem_addr2);
  sig_window_processor = &window;
  window.show();

  return app.exec();
}
