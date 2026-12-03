add_library(ooplab
  ./src/ooplab/dto.cpp
  ./src/ooplab/exec_program.cpp
)
target_include_directories(ooplab PUBLIC
  ./include
)
