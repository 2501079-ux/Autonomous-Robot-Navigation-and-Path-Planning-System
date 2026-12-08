#include "NavigationApp.hpp"

#include <stdexcept>

NavigationApp::NavigationApp(NavigationModel& model, std::string initialStatus)
    : model_(model),
      cellSize_(cellSizeFor(model)),
      window_(sf::VideoMode(windowSizeFor(model, cellSize_)),
              "Autonomous Robot Navigation"),
      status_(initialStatus) {
    if (!font_.openFromFile("C:/Windows/Fonts/arial.ttf") &&
        !font_.openFromFile("C:/Windows/Fonts/segoeui.ttf")) {
        throw std::runtime_error(
            "could not load Arial or Segoe UI from C:/Windows/Fonts");
    }
    if (!emojiFont_.openFromFile("C:/Windows/Fonts/seguiemj.ttf")) {
        throw std::runtime_error(
            "could not load Segoe UI Emoji from C:/Windows/Fonts");
    }
    window_.setFramerateLimit(60);
    refreshTitle();
}

int NavigationApp::run() {
    while (window_.isOpen()) {
        while (const auto event = window_.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window_.close();
            } else {
                handleEvent(*event);
            }
        }
        if (window_.isOpen()) {
            draw();
        }
    }
    return 0;
}

void NavigationApp::handleEvent(const sf::Event& event) {
    if (const auto* mouseButton = event.getIf<sf::Event::MouseButtonPressed>()) {
        const int cell = cellAt(mouseButton->position.x, mouseButton->position.y);
        if (cell < 0) {
            return;
        }
        try {
            if (mouseButton->button == sf::Mouse::Button::Left) {
                if (cell != model_.start() && cell != model_.goal()) {
                    model_.setBlocked(cell, !model_.isBlocked(cell));
                    status_ = model_.isBlocked(cell) ? "Obstacle added" : "Obstacle removed";
                }
            } else if (mouseButton->button == sf::Mouse::Button::Right) {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) ||
                    sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift)) {
                    model_.setGoal(cell);
                    status_ = "Goal moved";
                } else {
                    model_.setStart(cell);
                    status_ = "Start moved";
                }
            }
        } catch (const std::exception& error) {
            status_ = error.what();
        }
        refreshTitle();
        return;
    }

    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (keyPressed == nullptr) {
        return;
    }
    try {
        switch (keyPressed->code) {
        case sf::Keyboard::Key::Space:
            if (model_.findPath()) {
                status_ = "Path found: " +
                          std::to_string(model_.pathLength() - 1) + " steps";
            } else {
                status_ = "No path exists";
            }
            break;
        case sf::Keyboard::Key::S:
            model_.save("data/map.txt");
            status_ = "Map saved to data/map.txt";
            break;
        case sf::Keyboard::Key::L:
            model_.load("data/map.txt");
            recreateWindow();
            status_ = "Map loaded from data/map.txt";
            break;
        case sf::Keyboard::Key::C:
            model_.clearObstacles();
            status_ = "Obstacles cleared";
            break;
        case sf::Keyboard::Key::Escape:
            window_.close();
            break;
        default:
            break;
        }
    } catch (const std::exception& error) {
        status_ = error.what();
    }
    refreshTitle();
}

void NavigationApp::draw() {
    window_.clear(sf::Color(24, 28, 36));
    bool pathCells[NavigationModel::MaxCells] = {};
    for (int index = 0; index < model_.pathLength(); ++index) {
        pathCells[model_.path()[index]] = true;
    }

    sf::RectangleShape tile(sf::Vector2f(static_cast<float>(cellSize_ - 1),
                                         static_cast<float>(cellSize_ - 1)));
    static const sf::String robotEmoji(U"\U0001F916");
    static const sf::String boxEmoji(U"\U0001F4E6");
    static const sf::String personEmoji(U"\U0001F9CD");
    const unsigned int iconSize =
        static_cast<unsigned int>(cellSize_ > 10 ? cellSize_ - 6 : 8);
    for (int cell = 0; cell < model_.cellCount(); ++cell) {
        const int x = cell % model_.width();
        const int y = cell / model_.width();
        const sf::String* marker = nullptr;
        tile.setPosition(sf::Vector2f(static_cast<float>(x * cellSize_),
                                      static_cast<float>(y * cellSize_)));
        if (cell == model_.start()) {
            tile.setFillColor(sf::Color(217, 240, 223));
            marker = &robotEmoji;
        } else if (cell == model_.goal()) {
            tile.setFillColor(sf::Color(248, 221, 221));
            marker = &personEmoji;
        } else if (model_.isBlocked(cell)) {
            tile.setFillColor(sf::Color(225, 210, 183));
            marker = &boxEmoji;
        } else if (pathCells[cell]) {
            tile.setFillColor(sf::Color(70, 145, 230));
        } else {
            tile.setFillColor(sf::Color(215, 222, 230));
        }
        window_.draw(tile);
        if (marker != nullptr) {
            sf::Text icon(emojiFont_, *marker, iconSize);
            icon.setOrigin(icon.getLocalBounds().getCenter());
            icon.setPosition(sf::Vector2f(
                static_cast<float>(x * cellSize_) + cellSize_ / 2.f,
                static_cast<float>(y * cellSize_) + cellSize_ / 2.f));
            icon.setFillColor(sf::Color(40, 45, 54));
            window_.draw(icon);
        }
    }
    drawSidebar();
    window_.display();
}

void NavigationApp::drawSidebar() {
    const float panelX = static_cast<float>(model_.width() * cellSize_);
    const float panelHeight = static_cast<float>(window_.getSize().y);

    sf::RectangleShape panel(sf::Vector2f(static_cast<float>(SidebarWidth),
                                          panelHeight));
    panel.setPosition(sf::Vector2f(panelX, 0.f));
    panel.setFillColor(sf::Color(31, 37, 49));
    window_.draw(panel);

    sf::RectangleShape divider(sf::Vector2f(2.f, panelHeight));
    divider.setPosition(sf::Vector2f(panelX, 0.f));
    divider.setFillColor(sf::Color(70, 145, 230));
    window_.draw(divider);

    const auto drawText = [this, panelX](const std::string& value, float y,
                                         unsigned int size, sf::Color color) {
        sf::Text text(font_, value, size);
        text.setPosition(sf::Vector2f(panelX + 22.f, y));
        text.setFillColor(color);
        window_.draw(text);
    };

    const sf::Color headingColor(105, 175, 245);
    const sf::Color textColor(225, 231, 239);
    drawText("ROBOT NAVIGATION", 22.f, 21, sf::Color::White);
    drawText("ROUTE STATISTICS", 76.f, 16, headingColor);

    const BinarySearchTree& routeLengths = model_.routeLengths();
    drawText("Distinct lengths: " + std::to_string(routeLengths.size()),
             108.f, 15, textColor);
    if (routeLengths.size() == 0) {
        drawText("Shortest recorded: -", 136.f, 15, textColor);
        drawText("Longest recorded: -", 164.f, 15, textColor);
    } else {
        drawText("Shortest: " + std::to_string(routeLengths.minimum()) + " steps",
                 136.f, 15, textColor);
        drawText("Longest: " + std::to_string(routeLengths.maximum()) + " steps",
                 164.f, 15, textColor);
    }

    sf::RectangleShape separator(sf::Vector2f(
        static_cast<float>(SidebarWidth - 44), 1.f));
    separator.setPosition(sf::Vector2f(panelX + 22.f, 202.f));
    separator.setFillColor(sf::Color(75, 84, 99));
    window_.draw(separator);

    drawText("CONTROLS", 222.f, 16, headingColor);
    drawText("Left click: toggle wall", 254.f, 14, textColor);
    drawText("Right click: move start", 282.f, 14, textColor);
    drawText("Shift + right-click: move goal", 310.f, 14, textColor);
    drawText("Space: find shortest path", 338.f, 14, textColor);
    drawText("S: save map", 366.f, 14, textColor);
    drawText("L: load map", 394.f, 14, textColor);
    drawText("C: clear walls", 422.f, 14, textColor);
    drawText("Escape: close", 450.f, 14, textColor);
}

void NavigationApp::refreshTitle() {
    window_.setTitle("Robot Navigation | " + status_);
}

void NavigationApp::recreateWindow() {
    cellSize_ = cellSizeFor(model_);
    window_.create(sf::VideoMode(windowSizeFor(model_, cellSize_)),
                   "Autonomous Robot Navigation");
    window_.setFramerateLimit(60);
}

int NavigationApp::cellAt(int pixelX, int pixelY) const noexcept {
    if (pixelX < 0 || pixelY < 0 ||
        pixelX >= model_.width() * cellSize_ ||
        pixelY >= model_.height() * cellSize_) {
        return -1;
    }
    const int x = pixelX / cellSize_;
    const int y = pixelY / cellSize_;
    return y * model_.width() + x;
}

int NavigationApp::cellSizeFor(const NavigationModel& model) noexcept {
    int size = CellPixels;
    const int widthLimit = 1200 / model.width();
    const int heightLimit = 900 / model.height();
    if (widthLimit < size) {
        size = widthLimit;
    }
    if (heightLimit < size) {
        size = heightLimit;
    }
    return size < 1 ? 1 : size;
}

sf::Vector2u NavigationApp::windowSizeFor(const NavigationModel& model,
                                         int cellSize) noexcept {
    const unsigned int gridWidth =
        static_cast<unsigned int>(model.width() * cellSize);
    const unsigned int gridHeight =
        static_cast<unsigned int>(model.height() * cellSize);
    const unsigned int windowHeight =
        gridHeight > SidebarMinHeight ? gridHeight : SidebarMinHeight;
    return sf::Vector2u(gridWidth + SidebarWidth, windowHeight);
}
