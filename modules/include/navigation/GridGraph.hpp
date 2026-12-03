#pragma once

#include <functional>
#include <vector>

class GridGraph {
public:
    GridGraph(int width, int height);

    int width() const noexcept;
    int height() const noexcept;
    int nodeCount() const noexcept;
    bool containsNode(int node) const noexcept;

    std::vector<int> findPath(
        int start,
        int goal,
        const std::function<bool(int)>& isBlocked) const;

private:
    int width_;
    int height_;
    std::vector<std::vector<int>> adjacency_;
};
