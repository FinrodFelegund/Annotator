add_library(image "")

target_sources(image
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/BaseImage.cpp
        ${CMAKE_CURRENT_LIST_DIR}/OpenslideImage.cpp
        ${CMAKE_CURRENT_LIST_DIR}/TileCache.cpp
        ${CMAKE_CURRENT_LIST_DIR}/Tile.cpp
        ${CMAKE_CURRENT_LIST_DIR}/ImageFactory.cpp
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/BaseImage.h
        ${CMAKE_CURRENT_LIST_DIR}/OpenslideImage.h
        ${CMAKE_CURRENT_LIST_DIR}/TileCache.h
        ${CMAKE_CURRENT_LIST_DIR}/Tile.h
        ${CMAKE_CURRENT_LIST_DIR}/ImageFactory.h
)

target_include_directories(image
    PUBLIC
        ${PROJECT_SOURCE_DIR}/src
    PRIVATE
        ${OPENSLIDE_INCLUDE_DIR}
)

target_link_libraries(image
    PRIVATE
        ${OPENSLIDE_LIB}
)