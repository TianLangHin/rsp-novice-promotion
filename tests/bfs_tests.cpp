#include <gtest/gtest.h>

#include "bfs.hpp"

TEST(BfsTest, OneAndTwo) {
    EXPECT_EQ(rsp::bfs<int>(1, 2), 4);
}

TEST(BfsTest, TwoAndThree) {
    EXPECT_EQ(rsp::bfs<int>(2, 3), 6);
}
