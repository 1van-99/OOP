#include <iostream>
#include <optional>
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

#include "model/entities/Entity.h"
#include "model/entities/Mob.h"
#include "model/entities/Player.h"

int main() {
    // // Создаём окно 800x600 с заголовком
    // sf::RenderWindow window(sf::VideoMode({800, 600}), "Game SFML Test");
    //
    // // Главный цикл приложения
    // while (window.isOpen()) {
    //     // Обработка событий
    //     while (const std::optional event = window.pollEvent()) {
    //         if (event->is<sf::Event::Closed>()) {
    //             window.close();
    //         }
    //     }
    //
    //     // Отрисовка
    //     window.clear(sf::Color(30, 30, 50)); // Тёмно-синий фон
    //     window.display();
    // }

    std::vector<std::unique_ptr<Entity>> entities;
    entities.push_back(std::make_unique<Player>(400, 300, 20, 20, 150, 10, 50, 10));
    entities.push_back(std::make_unique<Mob>(800, 300, 20, 20, 80, 3, 10, 1));

    for (auto& e : entities) {
        std::cout << "before x=" << e->getX() << "\n";
        e->update(0.1f);
        std::cout << "after x=" << e->getX() << "\n";
    }

    return 0;
}
