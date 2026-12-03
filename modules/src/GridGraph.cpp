#include "navigation/GridGraph.hpp"

#include "ds/IntHashTable.hpp"
#include "ds/Queue.hpp"

#include <stdexcept>

GridGraph::GridGraph(int width, int height)
    : width_(width), height_(height) {
    if (width <= 0 || height <= 0 || width > 80 || height > 80) {
        throw std::invalid_argument("grid dimensions must be between 1 and 80");
    }
}

int GridGraph::width() const noexcept {
    return width_;
}

int GridGraph::height() const noexcept {
    return height_;
}

int GridGraph::nodeCount() const noexcept {
    return width_ * height_;
}

bool GridGraph::containsNode(int node) const noexcept {
    return node >= 0 && node < nodeCount();
}

bool GridGraph::findPath(int start, int goal,
                         bool (*isBlocked)(int, const void*),
                         const void* context, int* outputPath,
                         int pathCapacity, int& outputLength) const {
    outputLength = 0;
    if (!containsNode(start) || !containsNode(goal)) {
        throw std::out_of_range("start or goal is outside the graph");
    }
    if (isBlocked == nullptr || outputPath == nullptr ||
        pathCapacity < nodeCount()) {
        throw std::invalid_argument("path search requires a predicate and a full-size output buffer");
    }
    if (isBlocked(start, context) || isBlocked(goal, context)) {
        return false;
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
        const int x = current % width_;
        const int y = current / width_;
        int neighbors[4];
        int neighborCount = 0;
        if (x > 0) {
            neighbors[neighborCount++] = current - 1;
        }
        if (x + 1 < width_) {
            neighbors[neighborCount++] = current + 1;
        }
        if (y > 0) {
            neighbors[neighborCount++] = current - width_;
        }
        if (y + 1 < height_) {
            neighbors[neighborCount++] = current + width_;
        }
        for (int index = 0; index < neighborCount; ++index) {
            const int neighbor = neighbors[index];
            if (!predecessor.contains(neighbor) &&
                !isBlocked(neighbor, context)) {
                predecessor.insert(neighbor, current);
                frontier.enqueue(neighbor);
            }
        }
    }

    if (!predecessor.contains(goal)) {
        return false;
    }

    int node = goal;
    while (node != start) {
        outputPath[outputLength++] = node;
        node = predecessor.at(node);
    }
    outputPath[outputLength++] = start;
    for (int left = 0, right = outputLength - 1; left < right; ++left, --right) {
        const int temporary = outputPath[left];
        outputPath[left] = outputPath[right];
        outputPath[right] = temporary;
    }
    return true;
}
