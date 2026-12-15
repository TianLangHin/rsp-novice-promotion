#ifndef DFS_HPP
#define DFS_HPP

#include "graph.hpp"

namespace rsp {

template <typename T>
T dfs(T a, T b) {
    return rsp::graph<T>(a) - b;
}

}

#endif
