#include "navigation/GridGraph.hpp"

#include "ds/IntHashTable.hpp"
#include "ds/Queue.hpp"

#include <stdexcept>

GridGraph::GridGraph(int width, int height)
    : width_(width), height_(height) {
    if (width <= 0 || height <= 0 || width > 80 || height > 80) {
        throw std::invalid_argument("grid dimensions must be between 1 and 80");
    }

    adjacency_.resize(static_cast<std::size_t>(width_) *
                      static_cast<std::size_t>(height_));
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            const int node = y * width_ + x;
            if (x > 0) {
                adjacency_[node].push_back(node - 1);
            }
            if (x + 1 < width_) {
                adjacency_[node].push_back(node + 1);
            }
            if (y > 0) {
                adjacency_[node].push_back(node - width_);
            }
            if (y + 1 < height_) {
                adjacency_[node].push_back(node + width_);
            }
        }
    }
}

int GridGraph::width() const noexcept {
    return width_;
}

int GridGraph::height() const noexcept {
    return height_;
}

int GridGraph::nodeCount() const noexcept {
    return static_cast<int>(adjacency_.size());
}

bool GridGraph::containsNode(int node) const noexcept {
    return node >= 0 && node < nodeCount();
}

std::vector<int> GridGraph::findPath(
    int start,
    int goal,
    const std::function<bool(int)>& isBlocked) const {
    if (!containsNode(start) || !containsNode(goal)) {
        throw std::out_of_range("start or goal is outside the graph");
    }
    if (isBlocked(start) || isBlocked(goal)) {
        return {};
    }

    Queue frontier;
    IntHashTable predecessor;
    predecessor.insert(start, start);
    frontier.enqueue(start);

    while (!frontier.empty()) {
        const int current = frontier.dequeue();
        if (current == goal) {
            break;
        }
        for (const int neighbor : adjacency_[current]) {
            if (!predecessor.contains(neighbor) && !isBlocked(neighbor)) {
                predecessor.insert(neighbor, current);
                frontier.enqueue(neighbor);
            }
        }
    }

    if (!predecessor.contains(goal)) {
        return {};
    }

    std::vector<int> path;
    for (int node = goal;; node = predecessor.at(node)) {
        path.push_back(node);
        if (node == start) {
            break;
        }
    }
    return {path.rbegin(), path.rend()};
}
