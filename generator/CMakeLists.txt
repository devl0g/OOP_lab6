add_executable(Object2
  ./src/main.cpp
  ./src/window.cpp
)
target_link_libraries(Object2 PRIVATE Qt6::Widgets ooplab)
qt_finalize_target(Object2)
