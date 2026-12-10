#include "NavigationApp.hpp"

#include <optional>

NavigationApp::NavigationApp(NavigationModel& model, std::string initialStatus)
    : model_(model),
      cellSize_(cellSizeFor(model)),
      window_(sf::VideoMode({static_cast<unsigned int>(model.width() * cellSize_),
                             static_cast<unsigned int>(model.height() * cellSize_)}),
              "Autonomous Robot Navigation"),
      status_(initialStatus) {
    window_.setFramerateLimit(60);
    refreshTitle();
}

int NavigationApp::run() {
    while (window_.isOpen()) {
        while (const std::optional<sf::Event> event = window_.pollEvent()) {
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
    if (const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>()) {
        const int cell = cellAt(mouse->position.x, mouse->position.y);
        if (cell < 0) {
            return;
        }
        try {
            if (mouse->button == sf::Mouse::Button::Left) {
                if (cell != model_.start() && cell != model_.goal()) {
                    model_.setBlocked(cell, !model_.isBlocked(cell));
                    status_ = model_.isBlocked(cell) ? "Obstacle added" : "Obstacle removed";
                }
            } else if (mouse->button == sf::Mouse::Button::Right) {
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

    const auto* key = event.getIf<sf::Event::KeyPressed>();
    if (key == nullptr) {
        return;
    }
    try {
        switch (key->code) {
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
    for (int cell = 0; cell < model_.cellCount(); ++cell) {
        const int x = cell % model_.width();
        const int y = cell / model_.width();
        tile.setPosition({static_cast<float>(x * cellSize_),
                          static_cast<float>(y * cellSize_)});
        if (cell == model_.start()) {
            tile.setFillColor(sf::Color(54, 190, 110));
        } else if (cell == model_.goal()) {
            tile.setFillColor(sf::Color(220, 75, 75));
        } else if (model_.isBlocked(cell)) {
            tile.setFillColor(sf::Color(35, 38, 45));
        } else if (pathCells[cell]) {
            tile.setFillColor(sf::Color(70, 145, 230));
        } else {
            tile.setFillColor(sf::Color(215, 222, 230));
        }
        window_.draw(tile);
    }
    window_.display();
}

void NavigationApp::refreshTitle() {
    window_.setTitle("Robot Navigation | Left: wall | Right: start | Shift+right: goal | "
                     "Space: route | S: save | L: load | C: clear | " +
                     status_);
}

void NavigationApp::recreateWindow() {
    cellSize_ = cellSizeFor(model_);
    window_.create(
        sf::VideoMode({static_cast<unsigned int>(model_.width() * cellSize_),
                       static_cast<unsigned int>(model_.height() * cellSize_)}),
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