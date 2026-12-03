add_executable(Lab6
  ./src/main.cpp
  ./src/popup.cpp
)
target_link_libraries(Lab6 PRIVATE Qt6::Widgets ooplab)
qt_finalize_target(Lab6)
