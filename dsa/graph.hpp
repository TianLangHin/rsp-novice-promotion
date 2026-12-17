#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <ranges>
#include <unordered_map>
#include <utility>
#include <vector>

namespace rsp {

template <typename T>
class Graph {
private:
    std::unordered_map<T, std::size_t> vertex_indices;
    std::vector<T> vertex_names;
    std::vector<std::vector<std::pair<std::size_t, int>>> adj;
    bool directed_;

    std::size_t key_to_index(T v) {
        if (!vertex_indices.contains(v)) {
            add_vertex(v);
        }
        return vertex_indices[v];
    }

public:
    Graph(bool d): vertex_names {}, vertex_indices {}, adj {}, directed_(d) {}

    // Unweighted initialiser
    Graph(bool d, std::initializer_list<std::pair<T, std::vector<T>>> list): directed_(d) {
        for (const std::pair<T, std::vector<T>>& element : list) {
            auto [u, edges] = element;
            if (edges.empty()) {
                add_vertex(u);
            }
            for (T v : edges) {
                add_edge_unweighted(u, v);
            }
        }
    }

    // Weighted initialiser
    Graph(bool d, std::initializer_list<std::pair<T, std::vector<std::pair<T, int>>>> list): directed_(d) {
        for (const std::pair<T, std::vector<std::pair<T, int>>>& element : list) {
            auto [u, edges] = element;
            if (edges.empty()) {
                add_vertex(u);
            }
            for (auto [v, weight] : edges) {
                add_edge_weighted(u, v, weight);
            }
        }
    }

    bool directed() {
        return directed_;
    }

    void add_edge_weighted(T src, T dst, int weight) {
        std::size_t src_index = key_to_index(src);
        std::size_t dst_index = key_to_index(dst);
        adj[src_index].push_back(std::pair {dst_index, weight});
        if (!directed_) {
            adj[dst_index].push_back(std::pair {src_index, weight});
        }
    }

    void add_edge_unweighted(T src, T dst) {
        add_edge_weighted(src, dst, 0);
    }

    void remove_edge(T src, T dst) {
        std::size_t src_index = key_to_index(src);
        std::size_t dst_index = key_to_index(dst);

        std::erase_if(adj[src_index], [&](auto& edge) { return edge.first == dst_index; });
        if (!directed_) {
            std::erase_if(adj[dst_index], [&](auto& edge) { return edge.first == src_index; });
        }
    }

    void add_vertex(T v) {
        vertex_indices[v] = vertex_indices.size();
        vertex_names.push_back(v);
        adj.push_back({});
    }

    void remove_vertex(T v) {
        if (!vertex_indices.contains(v)) {
            return;
        }
        std::size_t v_index = vertex_indices[v];

        vertex_indices.erase(v);
        vertex_names.erase(vertex_names.begin() + v_index);
        adj.erase(adj.begin() + v_index);
        for (std::size_t i = v_index; i < vertex_names.size(); ++i) {
            std::size_t new_index = --vertex_indices[vertex_names[i]];
            std::erase_if(adj[new_index], [](auto& edge) { return edge.first == v_index; });
        }
        for (auto& edges : adj) {
            for (auto& [v, w] : edges) {
                if (v > v_index) {
                    --v;
                }
            }
        }
    }

    std::vector<T>& vertices() {
        return vertex_names;
    }

    std::vector<T> unweighted_edges_from(T src) {
        if (!vertex_indices.contains(src)) {
            return {};
        }
        std::vector<T> unweighted_edges = adj[vertex_indices[src]]
            | std::views::transform([&](auto& edge) { return vertex_names[edge.first]; })
            | std::ranges::to<std::vector>();
        return unweighted_edges;
    }

    std::vector<std::pair<T, int>> weighted_edges_from(T src) {
        if (!vertex_indices.contains(src)) {
            return {};
        }
        std::vector<std::pair<T, int>> weighted_edges = adj[vertex_indices[src]]
            | std::views::transform([&](auto& edge) {
                auto [vertex, weight] = edge;
                return std::pair {vertex_names[edge.first], weight};
            })
            | std::ranges::to<std::vector>();
        return weighted_edges;
    }

    bool is_edge(T src, T dst) {
        if (!vertex_indices.contains(src) || !vertex_indices.contains(dst)) {
            return false;
        }
        std::vector<std::pair<T, int>>& edges = adj[vertex_indices[src]];
        return std::any_of(edges.begin(), edges.end(), [&](auto edge) {
            return edge.first == vertex_indices[dst];
        });
    }
};

}

#endif
