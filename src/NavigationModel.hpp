#pragma once

#include "ds/AvlTree.hpp"
#include "ds/BinarySearchTree.hpp"
#include "navigation/GridGraph.hpp"

#include <string>
#include <vector>

class NavigationModel {
public:
    static constexpr int DefaultWidth = 25;
    static constexpr int DefaultHeight = 18;

    NavigationModel(int width = DefaultWidth, int height = DefaultHeight);

    int width() const noexcept;
    int height() const noexcept;
    int start() const noexcept;
    int goal() const noexcept;
    int cellCount() const noexcept;
    bool isBlocked(int cell) const;
    const std::vector<int>& path() const noexcept;
    const BinarySearchTree& routeLengths() const noexcept;

    void setStart(int cell);
    void setGoal(int cell);
    void setBlocked(int cell, bool blocked);
    void clearObstacles() noexcept;
    bool findPath();

    void save(const std::string& filePath) const;
    void load(const std::string& filePath);

private:
    int width_;
    int height_;
    int start_;
    int goal_;
    GridGraph graph_;
    AvlTree obstacles_;
    BinarySearchTree routeLengths_;
    std::vector<int> path_;

    void validateCell(int cell) const;
};
