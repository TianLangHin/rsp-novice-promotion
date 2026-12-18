#ifndef DFS_HPP
#define DFS_HPP

#include <optional>
#include <unordered_map>

#include "graph.hpp"

namespace rsp {

enum class DfsTraversalState {
    Undiscovered,
    Discovered,
    Processed
};

template <typename Vertex>
using DfsStateArray = std::unordered_map<Vertex, DfsTraversalState>;

template <typename Vertex>
using DfsParentArray = std::unordered_map<Vertex, std::optional<Vertex>>;

template <typename Vertex>
using TimeArray = std::unordered_map<Vertex, unsigned long long>;

template <
    typename Vertex,
    class PredVertexEarly,
    class PredVertexLate,
    class PredEdge,
    class PredTerminate
>
void depth_first_search(
    rsp::Graph<Vertex>& g,
    Vertex u,
    PredVertexEarly process_vertex_early,
    PredVertexLate process_vertex_late,
    PredEdge process_edge,
    PredTerminate check_early_termination,
    DfsStateArray<Vertex>& state,
    DfsParentArray<Vertex>& parent,
    TimeArray<Vertex>& entry,
    TimeArray<Vertex>& exit,
    unsigned long long& time) {

    if (check_early_termination()) {
        return;
    }

    state[u] = DfsTraversalState::Discovered;
    entry[u] = ++time;

    process_vertex_early(u);

    for (auto& [v, w] : g.weighted_edges_from(u)) {
        if (state[v] == DfsTraversalState::Undiscovered) {

            parent[v] = u;
            process_edge(u, v, w);
            depth_first_search(g, v,
                process_vertex_early, process_vertex_late, process_edge,
                check_early_termination,
                state, parent, entry, exit, time);

        } else if (g.directed() || (state[v] == DfsTraversalState::Discovered && parent[u] != v)) {
            process_edge(u, v, w);
        }
    }

    process_vertex_late(u);

    exit[u] = ++time;
    state[u] = DfsTraversalState::Processed;
}

template <typename Vertex>
std::pair<DfsStateArray<Vertex>, DfsParentArray<Vertex>> initialise_dfs(rsp::Graph<Vertex>& g) {
    DfsStateArray<Vertex> state {};
    DfsParentArray<Vertex> parent {};
    for (Vertex& v : g.vertices()) {
        state[v] = DfsTraversalState::Undiscovered;
        parent[v] = std::nullopt;
    }
    return {state, parent};
}

template <
    typename Vertex,
    class PredVertexEarly,
    class PredVertexLate,
    class PredEdge,
    class PredTerminate
>
void depth_first_search(
    rsp::Graph<Vertex>& g,
    Vertex start,
    PredVertexEarly process_vertex_early,
    PredVertexLate process_vertex_late,
    PredEdge process_edge,
    PredTerminate check_early_termination) {

    auto [state, parent] = initialise_dfs(g);
    TimeArray<Vertex> entry {};
    TimeArray<Vertex> exit {};
    unsigned long long time = 0;

    depth_first_search(g, start,
        process_vertex_early, process_vertex_late, process_edge, check_early_termination,
        state, parent, entry, exit, time);
}

}

#endif
