#include "ooplab/exec_program.hpp"
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <unistd.h>
#include <filesystem>

static std::filesystem::path get_executable_dir_path() {
  std::error_code ec;
  std::filesystem::path exe_path = std::filesystem::read_symlink("/proc/self/exe", ec);
  
  if (ec) {
    std::cerr << "No path received: " << ec.message() << '\n';
    exit(1);
  }

  std::filesystem::path dir_path = exe_path.parent_path();

  return dir_path;
}

extern char **environ;

namespace ooplab {
  int run_program(Program type) {
    auto dir_path { get_executable_dir_path() };
    std::filesystem::path executable_path { dir_path };

    switch (type) {
    case Program::MAIN: executable_path /= "Lab6"; break;
    case Program::GENERATOR: executable_path /= "Object2"; break;
    case Program::CHARTS: executable_path /= "Object3"; break;
    }

    auto child_pid = fork();
    if (child_pid == -1) {
      std::cerr << "Couldn't create a subprocess: " << strerror(errno) << '\n';
      exit(1);
    }

    if (child_pid == 0) {
      auto exec_str { executable_path.generic_string() };
      char *argv[] { exec_str.data(), nullptr };
      execve(argv[0], argv, environ);

      std::cout << argv[0] << '\n';
      std::cerr << "Couldn't run the program: " << strerror(errno) << '\n';
      exit(1);
    }

    return child_pid;
  }
}
