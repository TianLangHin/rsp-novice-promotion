#include <gtest/gtest.h>

#include "bst_avl.hpp"
#include "bst_rb.hpp"

#include <numeric>
#include <random>
#include <set>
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

TEST(AVLTreeTest, RandomisedInsert) {
    int bound = 10000;
    int start_seed = 19937;
    int seed_count = 100;

    std::vector<int> numbers(bound);
    std::iota(numbers.begin(), numbers.end(), 1);

    for (int seed = start_seed; seed < start_seed + seed_count; ++seed) {
        std::mt19937 rng(seed);
        std::shuffle(numbers.begin(), numbers.end(), rng);

        std::set<int> ordered_set {};
        rsp::AVLTree<int> tree {};

        for (int number : numbers) {
            ordered_set.insert(number);
            tree.insert(number);

            EXPECT_EQ(ordered_set.size(), tree.size());
        }

        EXPECT_TRUE(tree.check_invariant());

        auto it_set = ordered_set.begin();
        auto it_tree = tree.begin();
        while (it_set != ordered_set.end() && it_tree != tree.end()) {
            EXPECT_EQ(*it_set, *it_tree);
            ++it_set;
            ++it_tree;
        }

        std::sort(numbers.begin(), numbers.end());
    }
}

TEST(AVLTreeTest, RandomisedDelete) {
    int bound = 1000;
    int start_seed = 19937;
    int seed_count = 50;

    std::vector<int> insertion_numbers(bound);
    std::vector<int> deletion_numbers(bound);
    std::iota(insertion_numbers.begin(), insertion_numbers.end(), 1);
    std::iota(deletion_numbers.begin(), deletion_numbers.end(), 1);

    for (int seed = start_seed; seed < start_seed + seed_count; ++seed) {
        std::mt19937 rng(seed);
        std::shuffle(insertion_numbers.begin(), insertion_numbers.end(), rng);
        std::shuffle(deletion_numbers.begin(), deletion_numbers.end(), rng);

        std::set<int> ordered_set {};
        rsp::AVLTree<int> tree {};

        for (int number : insertion_numbers) {
            ordered_set.insert(number);
            tree.insert(number);
        }

        for (int number : deletion_numbers) {
            ordered_set.erase(number);
            tree.remove(number);
            EXPECT_EQ(ordered_set.size(), tree.size());
            EXPECT_TRUE(tree.check_invariant());

            auto it_set = ordered_set.begin();
            auto it_tree = tree.begin();
            while (it_set != ordered_set.end() && it_tree != tree.end()) {
                EXPECT_EQ(*it_set, *it_tree);
                ++it_set;
                ++it_tree;
            }
        }

        std::sort(insertion_numbers.begin(), insertion_numbers.end());
        std::sort(deletion_numbers.begin(), deletion_numbers.end());
    }
}

TEST(AVLTreeTest, RandomisedInterleavingOperations) {
    int bound = 1000;
    int start_seed = 314159;
    int seed_count = 50;

    std::vector<int> insertion_numbers(bound);
    std::vector<int> deletion_numbers(bound);
    std::iota(insertion_numbers.begin(), insertion_numbers.end(), 1);
    std::iota(deletion_numbers.begin(), deletion_numbers.end(), 1);

    for (int seed = start_seed; seed < start_seed + seed_count; ++seed) {
        std::mt19937 rng(seed);
        std::shuffle(insertion_numbers.begin(), insertion_numbers.end(), rng);
        std::shuffle(deletion_numbers.begin(), deletion_numbers.end(), rng);

        std::set<int> ordered_set {};
        rsp::AVLTree<int> tree {};

        for (int i = 0; i < bound; ++i) {
            int insert_num = insertion_numbers[i];
            int delete_num = deletion_numbers[i];

            ordered_set.insert(insert_num);
            tree.insert(insert_num);
            EXPECT_EQ(ordered_set.size(), tree.size());
            EXPECT_TRUE(tree.check_invariant());

            ordered_set.erase(delete_num);
            tree.remove(delete_num);
            EXPECT_EQ(ordered_set.size(), tree.size());
            EXPECT_TRUE(tree.check_invariant());

            auto it_set = ordered_set.begin();
            auto it_tree = tree.begin();
            while (it_set != ordered_set.end() && it_tree != tree.end()) {
                EXPECT_EQ(*it_set, *it_tree);
                ++it_set;
                ++it_tree;
            }
        }

        std::sort(insertion_numbers.begin(), insertion_numbers.end());
        std::sort(deletion_numbers.begin(), deletion_numbers.end());
    }
}

TEST(AVLTreeTest, RandomisedLookups) {
    int bound = 1000000;
    int select = 10000;
    int seed = 31415;

    std::vector<int> numbers(bound);
    std::iota(numbers.begin(), numbers.end(), 1);

    std::mt19937 rng(seed);
    std::shuffle(numbers.begin(), numbers.end(), rng);

    std::set<int> ordered_set {};
    rsp::AVLTree<int> tree {};

    for (int i = 0; i < select; ++i) {
        int number = numbers[i];
        ordered_set.insert(number);
        tree.insert(number);
    }

    for (int number = 1; number <= bound; ++number) {
        EXPECT_EQ(ordered_set.contains(number), tree.contains(number));
    }
}

TEST(AVLTreeTest, BraceInitialisation) {
    rsp::AVLTree<int> tree {50, 25, 75, 12, 37, 62, 87, 1, 2, 3, 4, 5, 6, 6};
    std::vector<int> sorted_unique_values {1, 2, 3, 4, 5, 6, 12, 25, 37, 50, 62, 75, 87};

    std::vector<int> values {};
    for (int element : tree) {
        values.push_back(element);
        EXPECT_TRUE(tree.check_invariant());
    }

    EXPECT_EQ(tree.size(), 13);
    EXPECT_EQ(sorted_unique_values, values);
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

TEST(RedBlackTreeTest, RandomisedInsert) {
    int bound = 10000;
    int start_seed = 19937;
    int seed_count = 100;

    std::vector<int> numbers(bound);
    std::iota(numbers.begin(), numbers.end(), 1);

    for (int seed = start_seed; seed < start_seed + seed_count; ++seed) {
        std::mt19937 rng(seed);
        std::shuffle(numbers.begin(), numbers.end(), rng);

        std::set<int> ordered_set {};
        rsp::RedBlackTree<int> tree {};

        for (int number : numbers) {
            ordered_set.insert(number);
            tree.insert(number);

            EXPECT_EQ(ordered_set.size(), tree.size());
        }

        EXPECT_TRUE(tree.check_invariant());

        auto it_set = ordered_set.begin();
        auto it_tree = tree.begin();
        while (it_set != ordered_set.end() && it_tree != tree.end()) {
            EXPECT_EQ(*it_set, *it_tree);
            ++it_set;
            ++it_tree;
        }

        std::sort(numbers.begin(), numbers.end());
    }
}

TEST(RedBlackTreeTest, RandomisedDelete) {
    int bound = 1000;
    int start_seed = 19937;
    int seed_count = 50;

    std::vector<int> insertion_numbers(bound);
    std::vector<int> deletion_numbers(bound);
    std::iota(insertion_numbers.begin(), insertion_numbers.end(), 1);
    std::iota(deletion_numbers.begin(), deletion_numbers.end(), 1);

    for (int seed = start_seed; seed < start_seed + seed_count; ++seed) {
        std::mt19937 rng(seed);
        std::shuffle(insertion_numbers.begin(), insertion_numbers.end(), rng);
        std::shuffle(deletion_numbers.begin(), deletion_numbers.end(), rng);

        std::set<int> ordered_set {};
        rsp::RedBlackTree<int> tree {};

        for (int number : insertion_numbers) {
            ordered_set.insert(number);
            tree.insert(number);
        }

        for (int number : deletion_numbers) {
            ordered_set.erase(number);
            tree.remove(number);
            EXPECT_EQ(ordered_set.size(), tree.size());
            EXPECT_TRUE(tree.check_invariant());

            auto it_set = ordered_set.begin();
            auto it_tree = tree.begin();
            while (it_set != ordered_set.end() && it_tree != tree.end()) {
                EXPECT_EQ(*it_set, *it_tree);
                ++it_set;
                ++it_tree;
            }
        }

        std::sort(insertion_numbers.begin(), insertion_numbers.end());
        std::sort(deletion_numbers.begin(), deletion_numbers.end());
    }
}

TEST(RedBlackTreeTest, RandomisedInterleavingOperations) {
    int bound = 1000;
    int start_seed = 314159;
    int seed_count = 50;

    std::vector<int> insertion_numbers(bound);
    std::vector<int> deletion_numbers(bound);
    std::iota(insertion_numbers.begin(), insertion_numbers.end(), 1);
    std::iota(deletion_numbers.begin(), deletion_numbers.end(), 1);

    for (int seed = start_seed; seed < start_seed + seed_count; ++seed) {
        std::mt19937 rng(seed);
        std::shuffle(insertion_numbers.begin(), insertion_numbers.end(), rng);
        std::shuffle(deletion_numbers.begin(), deletion_numbers.end(), rng);

        std::set<int> ordered_set {};
        rsp::RedBlackTree<int> tree {};

        for (int i = 0; i < bound; ++i) {
            int insert_num = insertion_numbers[i];
            int delete_num = deletion_numbers[i];

            ordered_set.insert(insert_num);
            tree.insert(insert_num);
            EXPECT_EQ(ordered_set.size(), tree.size());
            EXPECT_TRUE(tree.check_invariant());

            ordered_set.erase(delete_num);
            tree.remove(delete_num);
            EXPECT_EQ(ordered_set.size(), tree.size());
            EXPECT_TRUE(tree.check_invariant());

            auto it_set = ordered_set.begin();
            auto it_tree = tree.begin();
            while (it_set != ordered_set.end() && it_tree != tree.end()) {
                EXPECT_EQ(*it_set, *it_tree);
                ++it_set;
                ++it_tree;
            }
        }

        std::sort(insertion_numbers.begin(), insertion_numbers.end());
        std::sort(deletion_numbers.begin(), deletion_numbers.end());
    }
}

TEST(RedBlackTreeTest, RandomisedLookups) {
    int bound = 1000000;
    int select = 10000;
    int seed = 31415;

    std::vector<int> numbers(bound);
    std::iota(numbers.begin(), numbers.end(), 1);

    std::mt19937 rng(seed);
    std::shuffle(numbers.begin(), numbers.end(), rng);

    std::set<int> ordered_set {};
    rsp::RedBlackTree<int> tree {};

    for (int i = 0; i < select; ++i) {
        int number = numbers[i];
        ordered_set.insert(number);
        tree.insert(number);
    }

    for (int number = 1; number <= bound; ++number) {
        EXPECT_EQ(ordered_set.contains(number), tree.contains(number));
    }
}

TEST(RedBlackTreeTest, BraceInitialisation) {
    rsp::RedBlackTree<int> tree {50, 25, 75, 12, 37, 62, 87, 1, 2, 3, 4, 5, 6, 6};
    std::vector<int> sorted_unique_values {1, 2, 3, 4, 5, 6, 12, 25, 37, 50, 62, 75, 87};

    std::vector<int> values {};
    for (int element : tree) {
        values.push_back(element);
        EXPECT_TRUE(tree.check_invariant());
    }

    EXPECT_EQ(tree.size(), 13);
    EXPECT_EQ(sorted_unique_values, values);
}
