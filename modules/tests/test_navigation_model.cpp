#include "NavigationModel.hpp"
#include "test_support.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>

int main() {
    const auto file =
        std::filesystem::temp_directory_path() / "autonav-model-test.map";
    NavigationModel model(5, 4);
    model.setBlocked(1, true);
    model.setStart(5);
    model.setGoal(19);
    require(model.findPath(), "model should find a route");
    require(model.routeLengths().size() == 1,
            "model should record a route length");
    model.save(file.string());

    NavigationModel loaded;
    loaded.load(file.string());
    require(loaded.width() == 5 && loaded.height() == 4,
            "load should restore dimensions");
    require(loaded.start() == 5 && loaded.goal() == 19,
            "load should restore endpoints");
    require(loaded.isBlocked(1), "load should restore obstacles");
    require(loaded.findPath(), "loaded map should be navigable");

    {
        std::ofstream invalid(file);
        invalid << "AUTONAV 1\n5 4 0 19 1\n0\n";
    }
    const int priorWidth = loaded.width();
    bool threw = false;
    try {
        loaded.load(file.string());
    } catch (const std::runtime_error&) {
        threw = true;
    }
    require(threw, "invalid map should be rejected");
    require(loaded.width() == priorWidth,
            "failed load should not replace the current map");
    std::filesystem::remove(file);
}
