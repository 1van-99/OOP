#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "../model/Game.h"

class View {
    sf::RenderWindow &_window;
    sf::View _camera;
    sf::Font _font;
    bool _fontLoaded = false;

    sf::Texture _baseTex;
    sf::Texture _playerTex;
    sf::Texture _mobBasicTex;
    sf::Texture _mobFastTex;
    sf::Texture _mobTankTex;
    sf::Texture _turretTex;
    sf::Texture _projectileTex;

public:
    explicit View(sf::RenderWindow &window);

    void render(const Game &game);

private:
    void drawText(const std::string &str, float x, float y, unsigned int size);

    void drawHpBar(sf::Vector2f barPos, sf::Vector2f textPos,
                   float ratio, int hp, int maxHp,
                   const std::string &label, sf::Color fillColor);

    void setupCam(const Game &game);
};
