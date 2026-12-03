cmake_minimum_required(VERSION 4.3.0)

# Project set up

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(BUILD_SHARED_LIBS TRUE)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

project(Lab6 VERSION 0.1.0 LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Widgets QuickWidgets Graphs)
qt_standard_project_setup()

# Libraries
add_subdirectory(${CMAKE_SOURCE_DIR}/shared)

# Executables

## Main Executable
add_subdirectory(${CMAKE_SOURCE_DIR}/main)

## Generator Executable
add_subdirectory(${CMAKE_SOURCE_DIR}/generator)

## Charts Executable
add_subdirectory(${CMAKE_SOURCE_DIR}/charts)
