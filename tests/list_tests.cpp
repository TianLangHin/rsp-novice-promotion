#include <gtest/gtest.h>

#include <vector>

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

TEST(ListTest, PushBackFiveItemsAndIterate) {
    std::vector<int> values {2, 4, 3, 1, 5};
    rsp::LinkedList<int> list {};
    for (int value : values) {
        list.push_back(value);
    }
    EXPECT_EQ(list.size(), 5);

    std::size_t index = 0;
    for (int element : list) {
        EXPECT_EQ(element, values[index++]);
    }
}

TEST(ListTest, PushFrontFiveItemsAndIterate) {
    std::vector<int> values {2, 4, 3, 1, 5};
    rsp::LinkedList<int> list {};
    for (int value : values) {
        list.push_front(value);
    }
    EXPECT_EQ(list.size(), 5);

    for (int element : list) {
        EXPECT_EQ(element, values.back());
        values.pop_back();
    }
}

TEST(ListTest, IterationBackAndForth) {
    std::vector<int> values {2, 4, 3, 1, 5};
    std::vector<int> reversed_values {5, 1, 3, 4, 2};

    rsp::LinkedList<int> list {};
    for (int value : values) {
        list.push_back(value);
    }

    std::vector<int> forwards {};
    for (auto it = list.begin(); it != list.end(); ++it) {
        forwards.push_back(*it);
    }

    std::vector<int> backwards {};
    for (auto it = list.rbegin(); it != list.rend(); --it) {
        backwards.push_back(*it);
    }

    EXPECT_EQ(values, forwards);
    EXPECT_EQ(reversed_values, backwards);
}
