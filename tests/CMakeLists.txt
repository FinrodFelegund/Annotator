find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(UnitTests model/image/TileCacheTest.cpp)
target_link_libraries(UnitTests PRIVATE image GTest::gtest_main)
gtest_discover_tests(UnitTests)