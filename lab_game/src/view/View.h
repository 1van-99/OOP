#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "../model/Game.h"

class View {
    sf::RenderWindow &_window;
    sf::View _camera;
    sf::Font _font;
    bool _fontLoaded = false;

public:
    explicit View(sf::RenderWindow &window);

    void render(const Game &game);

private:
    void drawText(const std::string &str, float x, float y, unsigned int size);

    void setupCam(const Game &game);
};
