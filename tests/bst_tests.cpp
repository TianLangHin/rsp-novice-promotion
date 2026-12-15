#include <gtest/gtest.h>

#include "bst.hpp"

TEST(BstTest, OneAndTwo) {
    EXPECT_EQ(rsp::bst<int>(1, 2), 2);
}

TEST(BstTest, TwoAndThree) {
    EXPECT_EQ(rsp::bst<int>(2, 3), 6);
}
