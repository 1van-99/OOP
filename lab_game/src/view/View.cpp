#include "View.h"
#include "../model/entities/Mob.h"
#include "../model/entities/Base.h"
#include "../model/entities/Player.h"
#include "../model/entities/Projectile.h"

void View::render(const Game &game) {
    _window.clear(sf::Color(30, 30, 50));

    auto &currentEntities = game.getEntities();
    for (const auto &e: currentEntities) {
        if (!e->isAlive()) continue;
        sf::RectangleShape rect({e->getWidth(), e->getHeight()});
        rect.setPosition({e->getX(), e->getY()});
        if (dynamic_cast<Player *>(e.get())) rect.setFillColor(sf::Color::Green);
        else if (dynamic_cast<Base *>(e.get())) rect.setFillColor(sf::Color::Blue);
        else if (auto *mob = dynamic_cast<Mob *>(e.get())) {
            float ratio = static_cast<float>(mob->getHp()) / static_cast<float>(mob->getMaxHp());
            if (ratio > 0.67) {
                rect.setFillColor(sf::Color(255, 0,0));
            } else if (ratio > 0.33f) {
                rect.setFillColor(sf::Color(255, 80, 80));
            } else {
                rect.setFillColor(sf::Color(255, 160, 160));
            }
        }
        else if (dynamic_cast<Projectile*>(e.get())) rect.setFillColor(sf::Color::Yellow);
        else rect.setFillColor(sf::Color::White);
        _window.draw(rect);
    }

    const Player *player = game.getPlayer();
    if (player != nullptr && player->isAlive()) {
        const float dotRadius = 3.0f;
        float offset = player->getWidth() / 4.0f;
        float cx = player->getX() + player->getWidth() / 2.0f;
        float cy = player->getY() + player->getHeight() / 2.0f;
        float dotX = cx + player->getFacingX() * offset;
        float dotY = cy + player->getFacingY() * offset;

        sf::CircleShape dot(dotRadius);
        dot.setFillColor(sf::Color::Red);
        dot.setPosition({dotX - dotRadius, dotY - dotRadius});
        _window.draw(dot);
    }

    const Base *base = game.getBase();
    if (base != nullptr && base->getMaxHp() > 0) {
        float ratio = static_cast<float>(base->getHp()) / static_cast<float>(base->getMaxHp());
        sf::RectangleShape hpBackLine({200, 20});
        hpBackLine.setPosition({10, 10});
        hpBackLine.setFillColor(sf::Color(107, 107, 107));
        _window.draw(hpBackLine);
        sf::RectangleShape hpFilledLine({200 * ratio, 20});
        hpFilledLine.setPosition({10, 10});
        hpFilledLine.setFillColor(sf::Color(248, 0, 0));
        _window.draw(hpFilledLine);
    }

    _window.display();
}
