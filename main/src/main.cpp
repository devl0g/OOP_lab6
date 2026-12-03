#include "ooplab/exec_program.hpp"
#include <iostream>

int main() {
  ooplab::run_program(ooplab::Program::GENERATOR);
  std::cout << 1 << '\n';
}
