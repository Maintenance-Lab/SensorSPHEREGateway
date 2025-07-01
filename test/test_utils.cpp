#include "utils.hpp"
#include "gtest/gtest.h"

// TEST(UtilsTests, GetMACFromTopic) {
//     std::string test1 = "data/FF:FF:FF:FF:FF:FF/msg";
//     std::string test1Expected = "FF:FF:FF:FF:FF:FF";
//     std::string ret = getMACFromTopic(test1);
//     ASSERT_STREQ(test1Expected.c_str(), ret.c_str());
// }
//
// TEST(UtilsTests, GetBridge) {
//     std::string test1 = "data/FF:FF:FF:FF:FF:FF/msg";
//     std::string test1Expected = "bridge/data/FF:FF:FF:FF:FF:FF/msg";
//     std::string ret = getBridgeTopic(test1);
//     ASSERT_STREQ(test1Expected.c_str(), ret.c_str());
// }

TEST(UtilsTests, VecToString) {
    std::vector<std::string> input{"FF:FA", "FF:FC"};
    std::string expected = "[ FF:FA, FF:FC]";
    std::string ret = ssphere::utils::vec_to_string(input);
    ASSERT_STREQ(expected.c_str(), ret.c_str());
}
