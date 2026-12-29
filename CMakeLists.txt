cmake_minimum_required(VERSION 4.5)
project(Annotator)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED YES)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(FindQt)
include(FindOpenslide)

set(SOURCE_FILES
    main.cpp)


add_executable(${PROJECT_NAME} ${SOURCE_FILES})

target_include_directories(Annotator PRIVATE
    ${OPENSLIDE_INCLUDE_DIR}
)          

target_link_libraries(Annotator PRIVATE 
    Qt6::Widgets
    ${OPENSLIDELIB}
)
