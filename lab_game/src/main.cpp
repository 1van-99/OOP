#include <iostream>
#include <optional>
#include <SFML/Graphics.hpp>

int main() {
    // Создаём окно 800x600 с заголовком
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Game SFML Test");

    // Главный цикл приложения
    while (window.isOpen()) {
        // Обработка событий
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        // Отрисовка
        window.clear(sf::Color(30, 30, 50)); // Тёмно-синий фон
        window.display();
    }

    return 0;
}