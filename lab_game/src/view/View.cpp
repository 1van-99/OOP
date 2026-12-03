#include "View.h"
#include "../model/entities/Mob.h"

void View::render(const Game &game) {
    _window.clear(sf::Color(30, 30 ,50));

    auto& currentEntities = game.getEntities();
    for (const auto &e : currentEntities) {
        if (!e->isAlive()) continue;
        sf::RectangleShape rect({e->getWidth(), e->getHeight()});
        rect.setPosition({e->getX(), e->getY()});
        if (dynamic_cast<Player*>(e.get())) rect.setFillColor(sf::Color::Green);
        else if (dynamic_cast<Base*>(e.get())) rect.setFillColor(sf::Color::Blue);
        else if (dynamic_cast<Mob*>(e.get())) rect.setFillColor(sf::Color::Red);
        else rect.setFillColor(sf::Color::White);
        _window.draw(rect);
    }

    const Base* base = game.getBase();
    if (base != nullptr && base->getMaxHp() > 0) {
        float ratio = static_cast<float>(base->getHp()) / static_cast<float>(base->getMaxHp());
        sf::RectangleShape hpBackLine({200, 20});
        hpBackLine.setPosition({10,10});
        hpBackLine.setFillColor(sf::Color(107, 107,107));
        _window.draw(hpBackLine);
        sf::RectangleShape hpFilledLine({200 * ratio, 20});
        hpFilledLine.setPosition({10,10});
        hpFilledLine.setFillColor(sf::Color(248,0,0));
        _window.draw(hpFilledLine);
    }

    _window.display();
}
