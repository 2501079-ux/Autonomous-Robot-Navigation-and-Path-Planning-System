#pragma once

#include "NavigationModel.hpp"

#include <SFML/Graphics.hpp>

#include <string>

class NavigationApp {
public:
    explicit NavigationApp(NavigationModel& model, std::string initialStatus = {});

    int run();

private:
    static constexpr int CellPixels = 30;

    NavigationModel& model_;
    int cellSize_;
    sf::RenderWindow window_;
    std::string status_;

    static int cellSizeFor(const NavigationModel& model) noexcept;
    void handleEvent(const sf::Event& event);
    void draw();
    void refreshTitle();
    void recreateWindow();
    int cellAt(int pixelX, int pixelY) const noexcept;
};
