add_library(ooplab
  ./src/ooplab/shared_memory.cpp
  ./src/ooplab/exec_program.cpp
)
target_include_directories(ooplab PUBLIC
  ./include
)
