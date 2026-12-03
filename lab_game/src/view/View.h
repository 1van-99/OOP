#pragma once

#include <SFML/Graphics.hpp>
#include "../model/Game.h"

class View {
    sf::RenderWindow &_window;

public:
    explicit View(sf::RenderWindow &window) : _window(window) {
    }

    void render(const Game &game);
};
