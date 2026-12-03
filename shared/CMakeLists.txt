add_library(ooplab
  ./src/ooplab/shared_memory.cpp
)
target_link_directories(ooplab PUBLIC
  ./include/ooplab/shared_memory.hpp
)
