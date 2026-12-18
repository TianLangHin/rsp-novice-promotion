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

TEST(ListTest, RemoveElementFromStart) {
    rsp::LinkedList<int> list {};

    std::vector<int> values {3, 1, 4, 1, 5, 9};
    for (int value : values) {
        list.push_back(value);
    }
    EXPECT_EQ(list.size(), values.size());

    int item = 3;
    std::erase(values, item);
    list.remove(item);

    std::vector<int> new_values {};
    for (int element : list) {
        new_values.push_back(element);
    }
    EXPECT_EQ(new_values, values);
    EXPECT_EQ(list.size(), values.size());
    EXPECT_EQ(values.front(), list.front());
    EXPECT_EQ(values.back(), list.back());
}

TEST(ListTest, RemoveElementFromEnd) {
    rsp::LinkedList<int> list {};

    std::vector<int> values {3, 1, 4, 1, 5, 9};
    for (int value : values) {
        list.push_back(value);
    }
    EXPECT_EQ(list.size(), values.size());

    int item = 9;
    std::erase(values, item);
    list.remove(item);

    std::vector<int> new_values {};
    for (int element : list) {
        new_values.push_back(element);
    }
    EXPECT_EQ(new_values, values);
    EXPECT_EQ(list.size(), values.size());
    EXPECT_EQ(values.front(), list.front());
    EXPECT_EQ(values.back(), list.back());
}

TEST(ListTest, RemoveElementsFromMiddle) {
    rsp::LinkedList<int> list {};

    std::vector<int> values {3, 1, 4, 1, 5, 9};
    for (int value : values) {
        list.push_back(value);
    }
    EXPECT_EQ(list.size(), values.size());

    int item = 1;
    std::erase(values, item);
    list.remove(item);

    std::vector<int> new_values {};
    for (int element : list) {
        new_values.push_back(element);
    }
    EXPECT_EQ(new_values, values);
    EXPECT_EQ(list.size(), values.size());
    EXPECT_EQ(values.front(), list.front());
    EXPECT_EQ(values.back(), list.back());
}

TEST(ListTest, RemoveConsecutiveElements) {
    rsp::LinkedList<int> list {};

    std::vector<int> values {2, 6, 4, 3, 3, 8, 3, 2, 7, 9};
    for (int value : values) {
        list.push_back(value);
    }
    EXPECT_EQ(list.size(), values.size());

    int item = 3;
    std::erase(values, item);
    list.remove(item);

    std::vector<int> new_values {};
    for (int element : list) {
        new_values.push_back(element);
    }
    EXPECT_EQ(new_values, values);
    EXPECT_EQ(list.size(), values.size());
    EXPECT_EQ(values.front(), list.front());
    EXPECT_EQ(values.back(), list.back());
}

TEST(ListTest, RemoveFromVariousPlaces) {
    rsp::LinkedList<int> list {};

    std::vector<int> values {4, 1, 2, 3, 4, 4, 5, 4, 6, 7, 4};
    for (int value : values) {
        list.push_back(value);
    }
    EXPECT_EQ(list.size(), values.size());

    int item = 4;
    std::erase(values, item);
    list.remove(item);

    std::vector<int> new_values {};
    for (int element : list) {
        new_values.push_back(element);
    }
    EXPECT_EQ(new_values, values);
    EXPECT_EQ(list.size(), values.size());
    EXPECT_EQ(values.front(), list.front());
    EXPECT_EQ(values.back(), list.back());
}

TEST(ListTest, RemoveIfTesting) {
    rsp::LinkedList<int> list {};

    std::vector<int> values {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};
    for (int value : values) {
        list.push_back(value);
    }
    EXPECT_EQ(list.size(), values.size());

    std::erase_if(values, [](int x) { return x % 2 == 1; });
    list.remove_if([](auto x) { return x % 2 == 1; });

    EXPECT_EQ(list.size(), values.size());
    EXPECT_EQ(values.front(), list.front());
    EXPECT_EQ(values.back(), list.back());
}

TEST(ListTest, RemoveUntilEmpty) {
    rsp::LinkedList<int> list {};

    std::vector<int> values {1, 3, 5, 7, 9};
    for (int value : values) {
        list.push_back(value);
    }
    EXPECT_EQ(list.size(), values.size());

    list.remove_if([](auto x) { return x % 2 == 1; });

    EXPECT_EQ(list.size(), 0);
    EXPECT_EQ(list.begin().ptr, nullptr);
    EXPECT_EQ(list.rbegin().ptr, nullptr);
}

TEST(ListTest, RemoveItemOnceDespiteMultipleMatches) {
    rsp::LinkedList<int> list {3, 1, 4, 1, 5, 9};
    std::vector<int> values {3, 1, 4, 1, 5, 9};

    EXPECT_EQ(list.size(), values.size());

    list.remove_once(1);
    values.erase(values.begin() + 1);

    EXPECT_EQ(list.size(), values.size());

    std::vector<int> actual_values {};
    for (int element : list) {
        actual_values.push_back(element);
    }
    EXPECT_EQ(actual_values, values);
}

TEST(ListTest, InitialiserList) {
    rsp::LinkedList<int> list {1, 2, 3, 4, 5};
    EXPECT_EQ(list.size(), 5);

    std::vector<int> true_values {1, 2, 3, 4, 5};
    std::vector<int> transferred_values(list.begin(), list.end());

    EXPECT_EQ(true_values, transferred_values);
}

TEST(ListTest, ContainsTrueAndFalse) {
    rsp::LinkedList<int> list {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9};
    for (int i = 0; i <= 9; ++i) {
        EXPECT_EQ(list.contains(i), i != 0 && i != 7);
    }
}

TEST(ListTest, LinkedListReversal) {
    rsp::LinkedList<int> list {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9};

    std::vector<int> values {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9};
    std::reverse(values.begin(), values.end());

    list.reverse();

    int i = 0;
    for (int element : list) {
        EXPECT_EQ(element, values[i++]);
    }
    EXPECT_EQ(i, values.size());
}

TEST(ListTest, LargeListDestruction) {
    for (int i = 0; i < 3; ++i) {
        rsp::LinkedList<int> list {};
        for (int num = 0; num < 1000000; ++num) {
            list.push_back(num);
        }
        EXPECT_EQ(list.size(), 1000000);
    }
}
