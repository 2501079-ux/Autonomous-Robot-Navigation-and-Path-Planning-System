#include "navigation/GridGraph.hpp"
#include "test_support.hpp"

#include <stdexcept>

namespace {
bool noBlockedCells(int, const void*) {
    return false;
}

bool verticalWall(int node, const void*) {
    return node == 1 || node == 4 || node == 7;
}
}

int main() {
    GridGraph graph(3, 3);
    int path[9] = {};
    int pathLength = 0;
    require(graph.findPath(0, 8, noBlockedCells, nullptr, path, 9, pathLength),
            "open graph should have a path");
    require(path[0] == 0, "path should begin at the start node");
    require(path[pathLength - 1] == 8, "path should end at the goal node");
    require(pathLength == 5, "open 3x3 grid path should be shortest");

    require(!graph.findPath(0, 8, verticalWall, nullptr, path, 9, pathLength),
            "a complete wall should make the goal unreachable");
    require(graph.findPath(1, 8, noBlockedCells, nullptr, path, 9, pathLength) &&
                pathLength == 4,
            "path from node 1 to node 8 should have four nodes");
    bool threw = false;
    try {
        graph.findPath(-1, 8, noBlockedCells, nullptr, path, 9, pathLength);
    } catch (const std::out_of_range&) {
        threw = true;
    }
    require(threw, "out-of-range graph nodes should throw");
}
