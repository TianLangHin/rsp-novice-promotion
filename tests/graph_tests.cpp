#include <gtest/gtest.h>

#include <set>
#include <string>
#include <utility>
#include <vector>

#include "graph.hpp"

TEST(GraphTest, DirectedUnweightedInit) {
    rsp::Graph<std::string> g(true, {
        {"A", {"B", "C", "D"}},
        {"B", {"A", "C"}},
        {"C", {"D"}},
        {"D", {"B"}}
    });

    std::set<std::string> vertices {};
    std::set<std::pair<std::string, std::string>> edges {};
    for (std::string u : g.vertices()) {
        vertices.insert(u);
        for (std::string v : g.unweighted_edges_from(u)) {
            edges.insert({u, v});
        }
    }

    std::set<std::string> true_v {"A", "B", "C", "D"};
    std::set<std::pair<std::string, std::string>> true_e {
        {"A", "B"}, {"A", "C"}, {"A", "D"},
        {"B", "A"}, {"B", "C"},
        {"C", "D"},
        {"D", "B"}
    };

    EXPECT_EQ(true_v, vertices);
    EXPECT_EQ(true_e, edges);
}

TEST(GraphTest, UndirectedUnweightedInit) {
    rsp::Graph<std::string> g(false, {
        {"A", {"B", "C", "D"}},
        {"B", {"C", "E"}},
        {"C", {"D"}},
        {"D", {"B"}}
    });

    std::set<std::string> vertices {};
    std::set<std::pair<std::string, std::string>> edges {};
    for (std::string u : g.vertices()) {
        vertices.insert(u);
        for (std::string v : g.unweighted_edges_from(u)) {
            edges.insert({u, v});
        }
    }

    std::set<std::string> true_v {"A", "B", "C", "D", "E"};
    std::set<std::pair<std::string, std::string>> true_e {
        {"A", "B"}, {"A", "C"}, {"A", "D"},
        {"B", "A"}, {"B", "C"}, {"B", "D"}, {"B", "E"},
        {"C", "A"}, {"C", "B"}, {"C", "D"},
        {"D", "A"}, {"D", "B"}, {"D", "C"},
        {"E", "B"}
    };

    EXPECT_EQ(true_v, vertices);
    EXPECT_EQ(true_e, edges);
}

TEST(GraphTest, DirectedWeightedInit) {
    rsp::Graph<std::string> g(true, {
        {"A", {std::pair {"B", 1}, std::pair {"C", 2}, std::pair {"D", 5}}},
        {"B", {std::pair {"A", 7}, std::pair {"C", 3}}},
        {"C", {std::pair {"D", 4}}},
        {"D", {std::pair {"B", 6}}}
    });

    std::set<std::string> vertices {};
    std::set<std::tuple<std::string, std::string, int>> edges {};
    for (std::string u : g.vertices()) {
        vertices.insert(u);
        for (auto [v, w] : g.weighted_edges_from(u)) {
            edges.insert({u, v, w});
        }
    }

    std::set<std::string> true_v {"A", "B", "C", "D"};
    std::set<std::tuple<std::string, std::string, int>> true_e {
        {"A", "B", 1}, {"A", "C", 2}, {"A", "D", 5},
        {"B", "A", 7}, {"B", "C", 3},
        {"C", "D", 4},
        {"D", "B", 6}
    };

    EXPECT_EQ(true_v, vertices);
    EXPECT_EQ(true_e, edges);
}

TEST(GraphTest, UndirectedWeightedInit) {
    rsp::Graph<std::string> g(false, {
        {"A", {std::pair {"B", 1}, std::pair {"C", 2}, std::pair {"D", 5}}},
        {"B", {std::pair {"C", 7}, std::pair {"E", 3}}},
        {"C", {std::pair {"D", 4}}},
        {"D", {std::pair {"B", 6}}}
    });

    std::set<std::string> vertices {};
    std::set<std::tuple<std::string, std::string, int>> edges {};
    for (std::string u : g.vertices()) {
        vertices.insert(u);
        for (auto [v, w] : g.weighted_edges_from(u)) {
            edges.insert({u, v, w});
        }
    }

    std::set<std::string> true_v {"A", "B", "C", "D", "E"};
    std::set<std::tuple<std::string, std::string, int>> true_e {
        {"A", "B", 1}, {"A", "C", 2}, {"A", "D", 5},
        {"B", "A", 1}, {"B", "C", 7}, {"B", "D", 6}, {"B", "E", 3},
        {"C", "A", 2}, {"C", "B", 7}, {"C", "D", 4},
        {"D", "A", 5}, {"D", "B", 6}, {"D", "C", 4},
        {"E", "B", 3}
    };

    EXPECT_EQ(true_v, vertices);
    EXPECT_EQ(true_e, edges);
}

TEST(GraphTest, UnconnectedVertexInit) {
    rsp::Graph<std::string> g(true, {
        {"A", std::vector<std::string> {}},
        {"B", std::vector<std::string> {"C", "D"}},
        {"C", std::vector<std::string> {"B", "D"}},
        {"D", std::vector<std::string> {"B", "C"}}
    });

    std::set<std::string> vertices {};
    std::set<std::pair<std::string, std::string>> edges {};
    for (std::string u : g.vertices()) {
        vertices.insert(u);
        for (std::string v : g.unweighted_edges_from(u)) {
            edges.insert({u, v});
        }
    }

    std::set<std::string> true_v {"A", "B", "C", "D"};
    std::set<std::pair<std::string, std::string>> true_e {
        {"B", "C"}, {"B", "D"},
        {"C", "B"}, {"C", "D"},
        {"D", "B"}, {"D", "C"}
    };

    EXPECT_EQ(true_v, vertices);
    EXPECT_EQ(true_e, edges);
}
