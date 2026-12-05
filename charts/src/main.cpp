#include "ooplab/dto.hpp"
#include "ooplab/shared_memory.hpp"
#include "window.hpp"
#include <csignal>
#include <qapplication.h>
#include <unistd.h>

static ChartWindow* sig_window_processor { nullptr };

static void sig_usr_signal_handler(int) {
  if (sig_window_processor != nullptr) {
    sig_window_processor->load_frame();
  }
}

int main(int argc, char *argv[]) {
  struct sigaction action = { 0 };
  action.sa_handler = sig_usr_signal_handler;
  if (sigaction(SIGUSR2, &action, nullptr) == -1) {
    return 2;
  }

  ooplab::ReadOnlySharedMemory<ooplab::PointsFraming> ipc_memory2(".shmfd2");
  if (!ipc_memory2.load()) {
    return 3;
  }

  auto mem_addr2 { ipc_memory2.get() };
  if (mem_addr2 == nullptr) {
    return 4;
  }

  QApplication app(argc, argv);

  ChartWindow window(mem_addr2, nullptr);
  sig_window_processor = &window;
  window.show();

  kill(getppid(), SIGUSR1);

  return app.exec();
}
