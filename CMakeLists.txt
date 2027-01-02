cmake_minimum_required(VERSION 4.5)

project(AnnotatorApplication LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED YES)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_AUTOMOC ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(FindQt)
include(FindOpenslide)

add_subdirectory(src)
enable_testing()
add_subdirectory(tests)
