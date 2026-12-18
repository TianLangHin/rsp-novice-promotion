#ifndef BFS_HPP
#define BFS_HPP

#include <optional>
#include <queue>
#include <unordered_map>

#include "graph.hpp"

namespace rsp {

enum class BfsTraversalState {
    Undiscovered,
    Discovered,
    Processed
};

template <typename Vertex>
using BfsStateArray = std::unordered_map<Vertex, BfsTraversalState>;

template <typename Vertex>
using BfsParentArray = std::unordered_map<Vertex, std::optional<Vertex>>;

template <typename Vertex, class PredVertexEarly, class PredVertexLate, class PredEdge>
void breadth_first_search(
    rsp::Graph<Vertex>& g,
    Vertex start,
    PredVertexEarly process_vertex_early,
    PredVertexLate process_vertex_late,
    PredEdge process_edge,
    BfsStateArray<Vertex>& state,
    BfsParentArray<Vertex>& parent) {

    state[start] = BfsTraversalState::Discovered;
    std::queue<Vertex> q {};
    q.push(start);

    while (!q.empty()) {
        Vertex u = q.front();
        q.pop();

        process_vertex_early(u);

        state[u] = BfsTraversalState::Processed;

        for (auto& [v, w] : g.weighted_edges_from(u)) {
            if (g.directed() || state[v] == BfsTraversalState::Undiscovered) {
                process_edge(u, v, w);
            }
            if (state[v] == BfsTraversalState::Undiscovered) {
                state[v] = BfsTraversalState::Discovered;
                parent[v] = u;
                q.push(v);
            }
        }

        process_vertex_late(u);
    }
}

template <typename Vertex>
std::pair<BfsStateArray<Vertex>, BfsParentArray<Vertex>> initialise_bfs(rsp::Graph<Vertex>& g) {
    BfsStateArray<Vertex> state {};
    BfsParentArray<Vertex> parent {};
    for (Vertex& v : g.vertices()) {
        state[v] = BfsTraversalState::Undiscovered;
        parent[v] = std::nullopt;
    }
    return {state, parent};
}

template <typename Vertex, class PredVertexEarly, class PredVertexLate, class PredEdge>
void breadth_first_search(
    rsp::Graph<Vertex>& g,
    Vertex start,
    PredVertexEarly process_vertex_early,
    PredVertexLate process_vertex_late,
    PredEdge process_edge) {

    auto [state, parent] = initialise_bfs(g);
    breadth_first_search(g, start, process_vertex_early, process_vertex_late, process_edge, state, parent);
}

}

#endif
