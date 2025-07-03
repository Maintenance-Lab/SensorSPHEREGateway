# add_executable(
#         test_gtest
#         test_gtest.cpp
# )
# target_link_libraries(
#         test_gtest
#         GTest::gtest_main
# )

add_executable(
        test_utils
        test_utils.cpp
)
target_link_libraries(
        test_utils
        GTest::gtest_main
        sensorsphere
)

# add_executable(
#         test_mongodb
#         test_mongodb.cpp
# )
# target_link_libraries(
#         test_mongodb
#         GTest::gtest_main
#         dbinterface
# )


include(GoogleTest)
# gtest_discover_tests(test_gtest)
gtest_discover_tests(test_utils)
# gtest_discover_tests(test_mongodb)
