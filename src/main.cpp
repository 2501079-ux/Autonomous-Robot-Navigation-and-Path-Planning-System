#include "NavigationApp.hpp"

#include <filesystem>
#include <iostream>
#include <string>

int main() {
    NavigationModel model;
    std::string startupStatus;
    const std::string savePath = "data/map.txt";
    if (std::filesystem::exists(savePath)) {
        try {
            model.load(savePath);
            startupStatus = "Saved map loaded";
        } catch (const std::exception& error) {
            startupStatus = std::string("Map load failed: ") + error.what();
            std::cerr << startupStatus << '\n';
        }
    }

    try {
        NavigationApp app(model, startupStatus);
        return app.run();
    } catch (const std::exception& error) {
        std::cerr << "Could not start the SFML application: " << error.what() << '\n';
        return 1;
    }
}
