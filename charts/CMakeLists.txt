add_executable(Object3
  ./src/main.cpp
)
target_link_libraries(Object3 PRIVATE Qt6::Widgets)
qt_finalize_target(Object3)
