#include <gtest/gtest.h>

#include "dfs.hpp"

TEST(DfsTest, OneAndTwo) {
    EXPECT_EQ(rsp::dfs<int>(1, 2), 0);
}

TEST(DfsTest, TwoAndFour) {
    EXPECT_EQ(rsp::dfs<int>(2, 4), -1);
}
