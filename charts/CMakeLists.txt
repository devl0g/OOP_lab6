add_executable(Object3
  ./src/main.cpp
  ./src/window.cpp
)
target_link_libraries(Object3 PRIVATE Qt6::Widgets Qt6::Graphs Qt6::QuickWidgets ooplab)
qt_finalize_target(Object3)
