#include "NavigationApp.hpp"

#include <iostream>
#include <string>

int main() {
    NavigationModel model;
    std::string startupStatus;
    const std::string savePath = "data/map.txt";
    try {
        model.load(savePath);
        startupStatus = "Saved map loaded";
    } catch (const std::exception& error) {
        startupStatus = std::string("Could not load saved map; using default: ") +
                        error.what();
        std::cerr << startupStatus << '\n';
    }

    try {
        NavigationApp app(model, startupStatus);
        return app.run();
    } catch (const std::exception& error) {
        std::cerr << "Could not start the SFML application: " << error.what() << '\n';
        return 1;
    }
}
