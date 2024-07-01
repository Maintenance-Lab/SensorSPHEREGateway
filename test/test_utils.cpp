#include "gtest/gtest.h"
#include "utils.hpp"

TEST(UtilsTests, GetMACFromTopic) {
    std::string test1 = "data/FF:FF:FF:FF:FF:FF/msg";
    std::string test1Expected = "FF:FF:FF:FF:FF:FF";
    std::string ret = getMACFromTopic(test1);
    ASSERT_STREQ(test1Expected.c_str(), ret.c_str());
}

TEST(UtilsTests, GetBridge) {
    std::string test1 = "data/FF:FF:FF:FF:FF:FF/msg";
    std::string test1Expected = "bridge/data/FF:FF:FF:FF:FF:FF/msg";
    std::string ret = getBridgeTopic(test1);
    ASSERT_STREQ(test1Expected.c_str(), ret.c_str());
}
