message(STATUS "Looking for Openslide Library")

set(OPENSLIDE_ROOT "/usr/local/lib/openslide-bin-4.0.1.2")

if(OPENSLIDE_INCLUDE_DIR AND
   NOT EXISTS "${OPENSLIDE_INCLUDE_DIR}/openslide.h")
    unset(OPENSLIDE_INCLUDE_DIR CACHE)
endif()

find_path(OPENSLIDE_INCLUDE_DIR
          NAMES openslide.h
          PATHS "${OPENSLIDE_ROOT}/include/openslide"
          NO_DEFAULT_PATH
          REQUIRED
)

find_library(OPENSLIDE_LIB
             NAMES openslide
             PATHS "${OPENSLIDE_ROOT}/lib"
             NO_DEFAULT_PATH
             REQUIRED
)