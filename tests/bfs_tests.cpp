#include <gtest/gtest.h>

#include <optional>
#include <unordered_map>
#include <utility>
#include <vector>

#include "bfs.hpp"

TEST(BfsTest, NumberOfEdgesDirected) {
    rsp::Graph<char> g(true, {
        {'a', {'b'}},
        {'b', {'a', 'c', 'd'}},
        {'c', {'a', 'd'}}
    });

    std::vector<char> vertices {};
    std::vector<std::pair<char, char>> edges {};
    int edge_count = 0;

    auto p_v_early = [&](auto v) {
        vertices.push_back(v);
    };
    auto p_edge = [&](auto u, auto v, auto w) {
        edges.push_back({u, v});
        ++edge_count;
    };

    rsp::breadth_first_search(g, 'a', p_v_early, [](auto&&...) {}, p_edge);

    std::vector<char> true_vertices {'a', 'b', 'c', 'd'};
    std::vector<std::pair<char, char>> true_edges {
        {'a', 'b'}, {'b', 'a'}, {'b', 'c'}, {'b', 'd'}, {'c', 'a'}, {'c', 'd'}
    };
    EXPECT_EQ(vertices, true_vertices);
    EXPECT_EQ(edges, true_edges);
    EXPECT_EQ(edge_count, 6);
}

TEST(BfsTest, NumberOfEdgesUndirected) {
    rsp::Graph<char> g(false, {
        {'a', {'b'}},
        {'b', {'c', 'd'}},
        {'c', {'a', 'd'}},
        {'d', {'e', 'g', 'f'}},
        {'f', {'e'}}
    });

    std::vector<char> vertices {};
    std::vector<std::pair<char, char>> edges {};
    int edge_count = 0;

    auto p_v_early = [&](auto v) {
        vertices.push_back(v);
    };
    auto p_edge = [&](auto u, auto v, auto w) {
        edges.push_back({u, v});
        ++edge_count;
    };

    rsp::breadth_first_search(g, 'a', p_v_early, [](auto&&...) {}, p_edge);

    std::vector<char> true_vertices {'a', 'b', 'c', 'd', 'e', 'g', 'f'};
    std::vector<std::pair<char, char>> true_edges {
        {'a', 'b'},
        {'a', 'c'}, // The `{'c', 'a'}` undirected edge makes this traversed first.
        {'b', 'c'}, {'b', 'd'},
        {'c', 'd'},
        {'d', 'e'}, {'d', 'g'}, {'d', 'f'},
        {'e', 'f'}
    };
    EXPECT_EQ(vertices, true_vertices);
    EXPECT_EQ(edges, true_edges);
    EXPECT_EQ(edge_count, 9);
}

TEST(BfsTest, ConnectedComponents) {
    rsp::Graph<int> g(false, {
        {1, {7, 8, 10}},
        {2, {4, 6}},
        {3, {5}},
        {4, {6}},
        {5, {9}},
        {7, {8}},
        {8, {10}},
        {9, {11}}
    });

    int components = 0;
    auto [state, parent] = rsp::initialise_bfs(g);
    for (int& v : g.vertices()) {
        if (state[v] == rsp::BfsTraversalState::Undiscovered) {
            rsp::breadth_first_search(g, v, [](auto&&...) {}, [](auto&&...) {}, [](auto&&...) {}, state, parent);
            ++components;
        }
    }

    EXPECT_EQ(components, 3);
}

TEST(BfsTest, TwoColouringBipartite) {
    std::vector<char> partition_1 {'A', 'B', 'C'};
    std::vector<char> partition_2 {'a', 'b', 'c', 'd'};

    rsp::Graph<char> g(false);

    for (char c1 : partition_1) {
        for (char c2 : partition_2) {
            // All edges except A<->a, B<->b, and C<->c.
            if (static_cast<int>(c1) + 32 != static_cast<int>(c2)) {
                g.add_edge_unweighted(c1, c2);
            }
        }
    }

    std::unordered_map<char, std::optional<bool>> colour {};
    for (char& v : g.vertices()) {
        colour[v] = std::nullopt;
    }

    bool bipartite = true;
    auto process_edge = [&](char& u, char& v, int w) {
        if (colour[u] == colour[v]) {
            bipartite = false;
        }
        colour[v] = !colour[u].value();
    };

    auto [state, parent] = rsp::initialise_bfs(g);
    for (char& v : g.vertices()) {
        if (state[v] == rsp::BfsTraversalState::Undiscovered) {
            colour[v] = true;
            rsp::breadth_first_search(g, v, [](auto&&...) {}, [](auto&& ...) {}, process_edge, state, parent);
        }
    }

    EXPECT_TRUE(bipartite);
}

TEST(BfsTest, TwoColouringNonBipartite) {
    std::vector<char> partition_1 {'A', 'B', 'C'};
    std::vector<char> partition_2 {'a', 'b', 'c', 'd'};

    rsp::Graph<char> g(false);

    for (char c1 : partition_1) {
        for (char c2 : partition_2) {
            // All edges except A<->a, B<->b, and C<->c.
            if (static_cast<int>(c1) + 32 != static_cast<int>(c2)) {
                g.add_edge_unweighted(c1, c2);
            }
        }
    }

    // Add violating edge.
    g.add_edge_unweighted('a', 'b');

    std::unordered_map<char, std::optional<bool>> colour {};
    for (char& v : g.vertices()) {
        colour[v] = std::nullopt;
    }

    bool bipartite = true;
    auto process_edge = [&](char& u, char& v, int w) {
        if (colour[u] == colour[v]) {
            bipartite = false;
        }
        colour[v] = !colour[u].value();
    };

    auto [state, parent] = rsp::initialise_bfs(g);
    for (char& v : g.vertices()) {
        if (state[v] == rsp::BfsTraversalState::Undiscovered) {
            colour[v] = true;
            rsp::breadth_first_search(g, v, [](auto&&...) {}, [](auto&& ...) {}, process_edge, state, parent);
        }
    }

    EXPECT_FALSE(bipartite);
}
