#ifndef _LIB_OOPLAB_HEADER_EXEC_PROGRAM_HPP_
#define _LIB_OOPLAB_HEADER_EXEC_PROGRAM_HPP_

namespace ooplab {
  enum class Program : char {
    MAIN,
    GENERATOR,
    CHARTS
  };

  void run_program(Program type);
}

#endif
