#include <gtest/gtest.h>

#include "list.hpp"

TEST(ListTest, One) {
    EXPECT_EQ(rsp::list<int>(1), 0);
}

TEST(ListTest, Two) {
    EXPECT_EQ(rsp::list<int>(2), 1);
}
