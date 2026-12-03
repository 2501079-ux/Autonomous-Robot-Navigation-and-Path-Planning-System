#pragma once

class GridGraph {
public:
    GridGraph(int width, int height);

    int width() const noexcept;
    int height() const noexcept;
    int nodeCount() const noexcept;
    bool containsNode(int node) const noexcept;

    bool findPath(int start, int goal,
                  bool (*isBlocked)(int, const void*), const void* context,
                  int* outputPath, int pathCapacity, int& outputLength) const;

private:
    int width_;
    int height_;
};
