#include <gtest/gtest.h>

#include "list.hpp"

TEST(ListTest, OneItemPushBack) {
    rsp::LinkedList<int> list {};
    int element = 11;
    list.push_back(element);
    EXPECT_EQ(list.front(), element);
    EXPECT_EQ(list.back(), element);
    EXPECT_EQ(list.size(), 1);
}

TEST(ListTest, OneItemPushFront) {
    rsp::LinkedList<int> list {};
    int element = 12;
    list.push_front(element);
    EXPECT_EQ(list.front(), element);
    EXPECT_EQ(list.back(), element);
    EXPECT_EQ(list.size(), 1);
}

TEST(ListTest, PushFrontThenBack) {
    rsp::LinkedList<int> list {};
    int e1 = 11, e2 = 12;
    list.push_front(e1); // List is now [e1]
    list.push_back(e2);  // List is now [e1, e2]
    EXPECT_EQ(list.front(), e1);
    EXPECT_EQ(list.back(), e2);
    EXPECT_EQ(list.size(), 2);
}

TEST(ListTest, PushBackThenFront) {
    rsp::LinkedList<int> list {};
    int e1 = 11, e2 = 12;
    list.push_back(e1);  // List is now [e2]
    list.push_front(e2); // List is now [e2, e1]
    EXPECT_EQ(list.front(), e2);
    EXPECT_EQ(list.back(), e1);
    EXPECT_EQ(list.size(), 2);
}
