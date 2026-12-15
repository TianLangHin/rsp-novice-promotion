#ifndef BFS_HPP
#define BFS_HPP

#include "graph.hpp"

namespace rsp {

template <typename T>
T bfs(T a, T b) {
    return rsp::graph<T>(a) + b;
}

}

#endif
