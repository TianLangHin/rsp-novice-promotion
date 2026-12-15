#include <gtest/gtest.h>

#include "graph.hpp"

TEST(GraphTest, One) {
    EXPECT_EQ(rsp::graph<int>(1), 2);
}

TEST(GraphTest, Two) {
    EXPECT_EQ(rsp::graph<int>(2), 3);
}
