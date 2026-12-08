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
    static constexpr int SidebarWidth = 340;
    static constexpr int SidebarMinHeight = 540;

    NavigationModel& model_;
    int cellSize_;
    sf::Font font_;
    sf::Font emojiFont_;
    sf::RenderWindow window_;
    std::string status_;

    static int cellSizeFor(const NavigationModel& model) noexcept;
    static sf::Vector2u windowSizeFor(const NavigationModel& model,
                                      int cellSize) noexcept;
    void handleEvent(const sf::Event& event);
    void draw();
    void drawSidebar();
    void refreshTitle();
    void recreateWindow();
    int cellAt(int pixelX, int pixelY) const noexcept;
};
