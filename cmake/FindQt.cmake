message(STATUS "Looking for Qt6 Library")

list(APPEND CMAKE_PREFIX_PATH "/usr/local/lib/Qt/6.12.1/macos/lib/cmake/Qt6")

find_package(Qt6 COMPONENTS Widgets REQUIRED)