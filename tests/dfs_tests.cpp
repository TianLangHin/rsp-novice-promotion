#include <gtest/gtest.h>

#include "dfs.hpp"

TEST(DfsTest, CorrectTraversalDirected) {
    rsp::Graph<char> g(true, {
        {'a', {'b', 'c', 'd', 'e'}},
        {'b', {'c', 'd'}},
        {'c', {'d'}},
        {'e', {'f'}},
        {'f', {'g', 'h'}},
        {'h', {'g'}}
    });

    std::vector<char> vertices {};
    std::vector<std::pair<char, char>> edges {};

    auto p_v_early = [&](auto v) {
        vertices.push_back(v);
    };
    auto p_edge = [&](auto u, auto v, auto w) {
        edges.push_back({u, v});
    };
    auto check_stop = []() { return false; };

    rsp::depth_first_search(g, 'a', p_v_early, [](auto&&...) {}, p_edge, check_stop);

    std::vector<char> true_vertices {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};
    std::vector<std::pair<char, char>> true_edges {
        {'a', 'b'},
        {'b', 'c'},
        {'c', 'd'},
        {'b', 'd'},
        {'a', 'c'},
        {'a', 'd'},
        {'a', 'e'},
        {'e', 'f'},
        {'f', 'g'},
        {'f', 'h'},
        {'h', 'g'}
    };

    EXPECT_EQ(vertices, true_vertices);
    EXPECT_EQ(edges, true_edges);
}

TEST(DfsTest, CorrectTraversalUndirected) {
    rsp::Graph<char> g(false, {
        {'a', {'b', 'c', 'd', 'e'}},
        {'b', {'c', 'd'}},
        {'c', {'d'}},
        {'e', {'f'}},
        {'f', {'g', 'h'}},
        {'h', {'g'}}
    });

    std::vector<char> vertices {};
    std::vector<std::pair<char, char>> edges {};

    auto p_v_early = [&](auto v) {
        vertices.push_back(v);
    };
    auto p_edge = [&](auto u, auto v, auto w) {
        edges.push_back({u, v});
    };
    auto check_stop = []() { return false; };

    rsp::depth_first_search(g, 'a', p_v_early, [](auto&&...) {}, p_edge, check_stop);

    std::vector<char> true_vertices {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};
    std::vector<std::pair<char, char>> true_edges {
        {'a', 'b'},
        {'b', 'c'},
        {'c', 'a'},
        {'c', 'd'},
        {'d', 'a'},
        {'d', 'b'},
        {'a', 'e'},
        {'e', 'f'},
        {'f', 'g'},
        {'g', 'h'},
        {'h', 'f'}
    };

    EXPECT_EQ(vertices, true_vertices);
    EXPECT_EQ(edges, true_edges);
}

TEST(DfsTest, FindingCycle) {
    rsp::Graph<int> g(false, {
        {1, {2, 4, 5}},
        {2, {3}},
        {5, {6, 9, 10}},
        {6, {7, 8}},
        {8, {9}},
    });

    auto [state, parent] = initialise_dfs(g);
    rsp::TimeArray<int> entry {};
    rsp::TimeArray<int> exit {};
    unsigned long long time = 0;

    bool terminate = false;
    std::vector<int> cycle {};
    auto p_edge = [&](auto u, auto v, auto w) {
        if (parent[v] != u) {
            cycle.push_back(u);
            while (v != parent[u]) {
                cycle.push_back(parent[u].value());
                u = parent[u].value();
            }
            cycle.push_back(v);
            std::reverse(cycle.begin(), cycle.end());
            terminate = true;
        }
    };
    auto check_stop = [&]() { return terminate; };

    rsp::depth_first_search(
        g, 1,
        [](auto&&...) {}, [](auto&&...) {}, p_edge, check_stop,
        state, parent, entry, exit, time);

    std::vector<int> true_cycle {5, 6, 8, 9};

    EXPECT_TRUE(terminate);
    EXPECT_EQ(cycle, true_cycle);
}
