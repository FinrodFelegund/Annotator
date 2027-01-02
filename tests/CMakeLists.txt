find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(UnitTests 
    model/image/TileCacheTest.cpp
    model/image/FactoryTest.cpp)
target_link_libraries(UnitTests PRIVATE image GTest::gtest_main)
gtest_discover_tests(UnitTests)