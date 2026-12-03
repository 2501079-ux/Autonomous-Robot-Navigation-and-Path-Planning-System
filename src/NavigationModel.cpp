#include "NavigationModel.hpp"

#include <filesystem>
#include <fstream>
#include <set>
#include <stdexcept>
#include <utility>

NavigationModel::NavigationModel(int width, int height)
    : width_(width),
      height_(height),
      start_(0),
    goal_(width > 0 && width <= 80 && height > 0 && height <= 80
              ? width * height - 1
              : -1),
      graph_(width, height) {}

int NavigationModel::width() const noexcept {
    return width_;
}

int NavigationModel::height() const noexcept {
    return height_;
}

int NavigationModel::start() const noexcept {
    return start_;
}

int NavigationModel::goal() const noexcept {
    return goal_;
}

int NavigationModel::cellCount() const noexcept {
    return graph_.nodeCount();
}

bool NavigationModel::isBlocked(int cell) const {
    validateCell(cell);
    return obstacles_.contains(cell);
}

const std::vector<int>& NavigationModel::path() const noexcept {
    return path_;
}

const BinarySearchTree& NavigationModel::routeLengths() const noexcept {
    return routeLengths_;
}

void NavigationModel::setStart(int cell) {
    validateCell(cell);
    start_ = cell;
    obstacles_.erase(cell);
    path_.clear();
}

void NavigationModel::setGoal(int cell) {
    validateCell(cell);
    goal_ = cell;
    obstacles_.erase(cell);
    path_.clear();
}

void NavigationModel::setBlocked(int cell, bool blocked) {
    validateCell(cell);
    if (blocked && (cell == start_ || cell == goal_)) {
        throw std::invalid_argument("the start and goal cells cannot be obstacles");
    }
    if (blocked) {
        obstacles_.insert(cell);
    } else {
        obstacles_.erase(cell);
    }
    path_.clear();
}

void NavigationModel::clearObstacles() noexcept {
    obstacles_.clear();
    path_.clear();
}

bool NavigationModel::findPath() {
    path_ = graph_.findPath(start_, goal_,
                            [this](int cell) { return obstacles_.contains(cell); });
    if (path_.empty()) {
        return false;
    }
    routeLengths_.insert(static_cast<int>(path_.size()) - 1);
    return true;
}

void NavigationModel::save(const std::string& filePath) const {
    const std::filesystem::path destination(filePath);
    if (destination.has_parent_path()) {
        std::filesystem::create_directories(destination.parent_path());
    }

    std::ofstream output(destination);
    if (!output) {
        throw std::runtime_error("could not open map file for writing: " + filePath);
    }

    const auto blocked = obstacles_.size();
    output << "AUTONAV 1\n"
           << width_ << ' ' << height_ << ' ' << start_ << ' ' << goal_ << ' '
           << blocked << '\n';
    for (int cell = 0; cell < cellCount(); ++cell) {
        if (obstacles_.contains(cell)) {
            output << cell << '\n';
        }
    }
    output.flush();
    if (!output) {
        throw std::runtime_error("failed while writing map file: " + filePath);
    }
}

void NavigationModel::load(const std::string& filePath) {
    std::ifstream input(filePath);
    if (!input) {
        throw std::runtime_error("could not open map file for reading: " + filePath);
    }

    std::string marker;
    int version = 0;
    int width = 0;
    int height = 0;
    int start = -1;
    int goal = -1;
    std::size_t obstacleCount = 0;
    if (!(input >> marker >> version) || marker != "AUTONAV" || version != 1 ||
        !(input >> width >> height >> start >> goal >> obstacleCount)) {
        throw std::runtime_error("map file has an invalid header");
    }
    if (width <= 0 || width > 80 || height <= 0 || height > 80) {
        throw std::runtime_error("map dimensions must be between 1 and 80");
    }
    const int cells = width * height;
    if (start < 0 || start >= cells || goal < 0 || goal >= cells ||
        obstacleCount > static_cast<std::size_t>(cells)) {
        throw std::runtime_error("map file contains out-of-range values");
    }

    std::set<int> obstacles;
    for (std::size_t index = 0; index < obstacleCount; ++index) {
        int cell = -1;
        if (!(input >> cell) || cell < 0 || cell >= cells ||
            cell == start || cell == goal || !obstacles.insert(cell).second) {
            throw std::runtime_error("map file contains an invalid obstacle");
        }
    }
    std::string extra;
    if (input >> extra) {
        throw std::runtime_error("map file contains unexpected trailing data");
    }
    if (input.bad()) {
        throw std::runtime_error("failed while reading map file");
    }

    GridGraph replacementGraph(width, height);
    width_ = width;
    height_ = height;
    start_ = start;
    goal_ = goal;
    graph_ = std::move(replacementGraph);
    obstacles_.clear();
    for (const int cell : obstacles) {
        obstacles_.insert(cell);
    }
    routeLengths_.clear();
    path_.clear();
}

void NavigationModel::validateCell(int cell) const {
    if (!graph_.containsNode(cell)) {
        throw std::out_of_range("cell is outside the map");
    }
}
