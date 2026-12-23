#include <iostream>
#include <optional>
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <cstdlib>
#include <ctime>

#include "controller/Controller.h"
#include "model/Game.h"
#include "model/entities/Entity.h"
#include "model/entities/Mob.h"
#include "model/entities/Player.h"
#include "view/View.h"

int main() {
    sf::RenderWindow window(sf::VideoMode({1600, 900}), "My game");
    Game game;
    View view(window);
    Controller controller;
    sf::Clock clock;
    std::srand(std::time(nullptr));

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        // if window == closed?

        controller.handleInput(game);

        game.update(dt);

        view.render(game);
    }

    return 0;
}
