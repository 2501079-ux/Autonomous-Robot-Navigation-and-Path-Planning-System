#include "navigation/GridGraph.hpp"
#include "test_support.hpp"

#include <stdexcept>
#include <vector>

int main() {
    GridGraph graph(3, 3);
    const auto open = [](int) { return false; };
    const auto path = graph.findPath(0, 8, open);
    require(path.front() == 0, "path should begin at the start node");
    require(path.back() == 8, "path should end at the goal node");
    require(path.size() == 5, "open 3x3 grid path should be shortest");

    const auto wall = [](int node) { return node == 1 || node == 4 || node == 7; };
    require(graph.findPath(0, 8, wall).empty(),
            "a complete wall should make the goal unreachable");
    require(graph.findPath(1, 8, open).size() == 4,
            "path from node 1 to node 8 should have four nodes");
    bool threw = false;
    try {
        graph.findPath(-1, 8, open);
    } catch (const std::out_of_range&) {
        threw = true;
    }
    require(threw, "out-of-range graph nodes should throw");
}
