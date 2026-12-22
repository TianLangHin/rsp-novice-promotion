#include <gtest/gtest.h>

#include "bst_avl.hpp"
#include "bst_rb.hpp"

#include <numeric>
#include <random>
#include <vector>

TEST(AVLTreeTest, AscendingInsert) {
    int bound = 1000;
    std::vector<int> numbers(bound);
    std::iota(numbers.begin(), numbers.end(), 1);

    rsp::AVLTree<int> tree {};
    for (int number : numbers) {
        tree.insert(number);
        EXPECT_TRUE(tree.check_invariant());
    }

    std::vector<int> tree_values {};
    for (int element : tree) {
        tree_values.push_back(element);
    }

    EXPECT_EQ(numbers.size(), tree.size());
    EXPECT_EQ(numbers, tree_values);
}

TEST(AVLTreeTest, DescendingInsert) {
    int bound = 1000;
    std::vector<int> numbers(bound);
    std::iota(numbers.rbegin(), numbers.rend(), 1);

    rsp::AVLTree<int> tree {};
    for (int number : numbers) {
        tree.insert(number);
        EXPECT_TRUE(tree.check_invariant());
    }

    std::vector<int> tree_values {};
    for (int element : tree) {
        tree_values.push_back(element);
    }
    std::reverse(numbers.begin(), numbers.end());

    EXPECT_EQ(numbers.size(), tree.size());
    EXPECT_EQ(numbers, tree_values);
}

TEST(RedBlackTreeTest, AscendingInsert) {
    int bound = 1000;
    std::vector<int> numbers(bound);
    std::iota(numbers.begin(), numbers.end(), 1);

    rsp::RedBlackTree<int> tree {};
    for (int number : numbers) {
        tree.insert(number);
        EXPECT_TRUE(tree.check_invariant());
    }

    std::vector<int> tree_values {};
    for (int element : tree) {
        tree_values.push_back(element);
    }

    EXPECT_EQ(numbers.size(), tree.size());
    EXPECT_EQ(numbers, tree_values);
}

TEST(RedBlackTreeTest, DescendingInsert) {
    int bound = 1000;
    std::vector<int> numbers(bound);
    std::iota(numbers.rbegin(), numbers.rend(), 1);

    rsp::RedBlackTree<int> tree {};
    for (int number : numbers) {
        tree.insert(number);
        EXPECT_TRUE(tree.check_invariant());
    }

    std::vector<int> tree_values {};
    for (int element : tree) {
        tree_values.push_back(element);
    }
    std::reverse(numbers.begin(), numbers.end());

    EXPECT_EQ(numbers.size(), tree.size());
    EXPECT_EQ(numbers, tree_values);
}
