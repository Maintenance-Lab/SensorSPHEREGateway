#include <gtest/gtest.h>

// Demonstrate some basic assertions.
TEST(BasicTest, BasicAssertions) {
    // Expect two strings not to be equal.
    EXPECT_STRNE("hello", "world");
    // Expect equality.
    EXPECT_EQ(7 * 6, 42);
}

TEST(BasicTest, ArithmeticEQ) {
    EXPECT_EQ(2+2, 4);
    EXPECT_EQ(4-1, 3);
    EXPECT_EQ(3*3, 9);
    EXPECT_EQ(9/3, 3);

}

TEST(BasicTest, ArithmeticNEQ) {
    EXPECT_NE(2+2, 5);
    EXPECT_NE(4-1, 2);
    EXPECT_NE(3*3, 8);
    EXPECT_NE(9/3, 4);
}
