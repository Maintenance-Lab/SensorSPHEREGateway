add_executable(
        test_gtest
        test_gtest.cpp
)
target_link_libraries(
        test_gtest
        GTest::gtest_main
)

add_executable(
        test_utils
        test_utils.cpp
)
target_link_libraries(
        test_utils
        GTest::gtest_main
        utils
)

include(GoogleTest)
gtest_discover_tests(test_gtest)
gtest_discover_tests(test_utils)
