#include <iostream>
#include <optional>
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

#include "controller/Controller.h"
#include "model/Game.h"
#include "model/entities/Entity.h"
#include "model/entities/Mob.h"
#include "model/entities/Player.h"
#include "view/View.h"

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "My game");
    Game game;
    View view(window);
    Controller controller;
    sf::Clock clock;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        controller.handleInput(game);

        game.update(dt);

        view.render(game);
    }

    return 0;
}
