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

// Implements graph using adjacency list,
// supporting referring to vertices by arbitrary names (of type `T`).
template <typename T>
class Graph {
private:
    // These two members serve as lookups to and from the vertex names
    // and indices in the adjacency list.
    std::unordered_map<T, std::size_t> vertex_indices;
    std::vector<T> vertex_names;

    // The actual adjacency list. Only integer types are used here
    // to prevent having to store many potentially large vertex names of type `T`.
    std::vector<std::vector<std::pair<std::size_t, int>>> adj;

    // Keeps track of whether the graph is directed or not.
    bool directed_;

    // Helper function that converts a given vertex name to the index
    // internally used in the adjacency list representation.
    // If the vertex does not yet exist, it is added implicitly.
    // This allows users to add an edge to a new vertex conveniently.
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
        // The graph can be initialised with just edges without weights.
        for (const std::pair<T, std::vector<T>>& element : list) {
            auto [u, edges] = element;
            // We must always capture vertices even if they have no edges attached yet.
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
        // The graph can also be initialised with weighted edges: target vertex and weight.
        for (const std::pair<T, std::vector<std::pair<T, int>>>& element : list) {
            auto [u, edges] = element;
            // Again, we must always capture vertices even if they have no edges attached yet.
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

    // Add an edge from `src` to `dst` with a certain `weight`.
    // If this graph is undirected, the edge is represented in both directions.
    void add_edge_weighted(T src, T dst, int weight) {
        std::size_t src_index = key_to_index(src);
        std::size_t dst_index = key_to_index(dst);
        adj[src_index].push_back(std::pair {dst_index, weight});
        if (!directed_) {
            adj[dst_index].push_back(std::pair {src_index, weight});
        }
    }

    // Internally, when a graph is unweighted, the weight field is set to zero.
    void add_edge_unweighted(T src, T dst) {
        add_edge_weighted(src, dst, 0);
    }

    // Edge removal is considered in a directional manner if the graph is directed.
    // Otherwise, edges in either direction are removed.
    void remove_edge(T src, T dst) {
        std::size_t src_index = key_to_index(src);
        std::size_t dst_index = key_to_index(dst);

        std::erase_if(adj[src_index], [&](auto& edge) { return edge.first == dst_index; });
        if (!directed_) {
            std::erase_if(adj[dst_index], [&](auto& edge) { return edge.first == src_index; });
        }
    }

    // Adds a vertex without any edges connecting to it just yet.
    // Used as a subroutine in the `key_to_index` helper.
    void add_vertex(T v) {
        vertex_indices[v] = vertex_indices.size();
        vertex_names.push_back(v);
        adj.push_back({});
    }

    // When removing a vertex from a graph, all edges attached to it must be removed as well.
    void remove_vertex(T v) {
        // If this vertex does not already exist, this is a no-op.
        if (!vertex_indices.contains(v)) {
            return;
        }

        // The index to which `v` corresponds to, and will be removed.
        std::size_t v_index = vertex_indices[v];

        // Erase the vertex from the name lookups and outgoing edges in the adjacency list.
        vertex_indices.erase(v);
        vertex_names.erase(vertex_names.begin() + v_index);
        adj.erase(adj.begin() + v_index);

        // Update the IDs for all vertices whose IDs are greater than the one to be removed.
        for (std::size_t i = v_index; i < vertex_names.size(); ++i) {
            --vertex_indices[vertex_names[i]];
        }

        // Remove all edges incident to the removed vertex and update the references
        // to vertices of IDs greater than the removed one.
        for (auto& edges : adj) {
            std::erase_if(edges, [&](auto& edge) { return edge.first == v_index; });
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

    // Extract all vertices connected to `src` by an edge outgoing from `src`.
    std::vector<T> unweighted_edges_from(T src) {
        if (!vertex_indices.contains(src)) {
            return {};
        }
        std::vector<T> unweighted_edges = adj[vertex_indices[src]]
            | std::views::transform([&](auto& edge) { return vertex_names[edge.first]; })
            | std::ranges::to<std::vector>();
        return unweighted_edges;
    }

    // Extract all vertices connected to `src` by an edge outgoing from `src`,
    // as well as the associated edge weights.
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

    // Check whether there is an edge between `src` and `dst`.
    bool is_edge(T src, T dst) {
        // If neither vertex exists, then this cannot be true.
        if (!vertex_indices.contains(src) || !vertex_indices.contains(dst)) {
            return false;
        }

        std::vector<std::pair<std::size_t, int>>& src_edges = adj[vertex_indices[src]];
        bool src_to_dst = std::any_of(src_edges.begin(), src_edges.end(), [&](auto edge) {
            return edge.first == vertex_indices[dst];
        });

        // In the directed case, we only check for edges from `src` to `dst`.
        if (directed_) {
            return src_to_dst;
        }

        std::vector<std::pair<std::size_t, int>>& dst_edges = adj[vertex_indices[src]];
        bool dst_to_src = std::any_of(dst_edges.begin(), dst_edges.end(), [&](auto edge) {
            return edge.first == vertex_indices[src];
        });

        // In the undirected case, we check for edges in both directions.
        return src_to_dst || dst_to_src;
    }
};

}

#endif
