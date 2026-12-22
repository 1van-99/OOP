#include "View.h"
#include "../model/entities/Mob.h"
#include "../model/entities/Base.h"
#include "../model/entities/Player.h"
#include "../model/entities/Projectile.h"
#include "../model/entities/Turret.h"
#include <algorithm>
#include <iostream>
#include <string>

namespace {
    sf::Color mobBaseColor(MobType type) {
        switch (type) {
            case MobType::Fast:
                return sf::Color(255, 165, 0);   // оранжевый
            case MobType::Tank:
                return sf::Color(150, 0, 0);     // тёмно-красный
            case MobType::Basic:
                return sf::Color(255, 0, 0);
            default:
                return sf::Color(255, 0, 0);     // красный
        }
    }

    sf::Color tintByHp(sf::Color base, float ratio) {
        int boost = 160;
        if (ratio > 0.67f) {
            boost = 0;
        } else if (ratio > 0.33f) {
            boost = 80;
        }
        return sf::Color(
            std::min(255, static_cast<int>(base.r) + boost),
            std::min(255, static_cast<int>(base.g) + boost),
            std::min(255, static_cast<int>(base.b) + boost));
    }

    void drawEntityRect(sf::RenderWindow& window, const Entity& e, sf::Color color) {
        sf::RectangleShape rect({e.getWidth(), e.getHeight()});
        rect.setPosition({e.getX(), e.getY()});
        rect.setFillColor(color);
        window.draw(rect);
    }
}

View::View(sf::RenderWindow &window) : _window(window) {
    sf::Vector2u windowSize = _window.getSize();
    _camera.setSize({static_cast<float>(windowSize.x), static_cast<float>(windowSize.y)});

    std::string path = std::string(ASSETS_DIR) + "/font.ttf";
    _fontLoaded = _font.openFromFile(path);
    if (!_fontLoaded) {
        std::cout << "Warning: font not loaded from " << path << std::endl;
    }
}

void View::drawText(const std::string &str, float x, float y, unsigned int size) {
    if (!_fontLoaded) return;

    sf::Text text(_font, str, size);
    text.setPosition({x, y});
    text.setFillColor(sf::Color::White);
    _window.draw(text);
}

void View::setupCam(const Game &game) {
    const Player *player = game.getPlayer();
    const Base *base = game.getBase();
    float targetCx = 0.0f;
    float targetCy = 0.0f;

    if (player != nullptr && player->isAlive()) {
        targetCx = player->getX() + player->getWidth() / 2.0f;
        targetCy = player->getY() + player->getHeight() / 2.0f;
    } else if (base != nullptr) {
        targetCx = base->getX() + base->getWidth() / 2.0f;
        targetCy = base->getY() + base->getHeight() / 2.0f;
    } else {
        targetCx = game.getMapWidth() / 2.0f;
        targetCy = game.getMapHeight() / 2.0f;
    }

    sf::Vector2f camSize = _camera.getSize();
    float camHalfW = camSize.x / 2.0f;
    float camHalfH = camSize.y / 2.0f;

    float camX;
    if (game.getMapWidth() < camSize.x) {
        camX = game.getMapWidth() / 2.0f;
    } else {
        camX = std::clamp(targetCx, camHalfW, game.getMapWidth() - camHalfW);
    }

    float camY;
    if (game.getMapHeight() < camSize.y) {
        camY = game.getMapHeight() / 2.0f;
    } else {
        camY = std::clamp(targetCy, camHalfH, game.getMapHeight() - camHalfH);
    }

    _camera.setCenter({camX, camY});
    _window.setView(_camera);
}

void View::render(const Game &game) {
    _window.clear(sf::Color(30, 30, 50));

    const Player *player = game.getPlayer();
    const Base *base = game.getBase();

    setupCam(game);

    //База
    if (base != nullptr && base->isAlive()) {
        drawEntityRect(_window, *base, sf::Color::Blue);
    }

    // Игрок
    if (player != nullptr && player->isAlive()) {
        drawEntityRect(_window, *player, sf::Color::Green);
        //Направление взгляда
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

    // Турели
    for (const auto& turret : game.getTurrets()) {
        if (!turret->isAlive()) continue;
        drawEntityRect(_window, *turret, sf::Color(160, 50, 200));
    }

    // Мобы
    for (const auto& mob : game.getMobs()) {
        if (!mob->isAlive()) continue;
        sf::Color color = tintByHp(mobBaseColor(mob->getType()), mob->getHpRatio());
        drawEntityRect(_window, *mob, color);
    }

    // Снаряды
    for (const auto& proj : game.getProjectiles()) {
        if (!proj->isAlive()) continue;
        drawEntityRect(_window, *proj, sf::Color::Yellow);
    }

    _window.setView(_window.getDefaultView());

    if (base != nullptr) {
        float ratio = base->getHpRatio();

        sf::RectangleShape hpBackground({200, 20});
        hpBackground.setPosition({10, 10});
        hpBackground.setFillColor(sf::Color(107, 107, 107));
        _window.draw(hpBackground);

        sf::RectangleShape hpFilledLine({200 * ratio, 20});
        hpFilledLine.setPosition({10, 10});
        hpFilledLine.setFillColor(sf::Color(248, 0, 0));
        _window.draw(hpFilledLine);

        std::string baseTaxe = "Base: " + std::to_string(base->getHp()) + "/" + std::to_string(base->getMaxHp());
        drawText(baseTaxe, 220, 10, 16);
    }

    if (player != nullptr) {
        float ratio = player->getHpRatio();

        sf::RectangleShape bg({200, 20});
        bg.setPosition({10, 40});
        bg.setFillColor(sf::Color(107, 107, 107));
        _window.draw(bg);

        sf::RectangleShape fill({200 * ratio, 20});
        fill.setPosition({10, 40});
        fill.setFillColor(sf::Color(0, 200, 0));
        _window.draw(fill);

        std::string playerText = "Player: " + std::to_string(player->getHp())
                                 + "/" + std::to_string(player->getMaxHp());
        drawText(playerText, 220, 40, 16);
    }

    std::string killsText = "Kills: " + std::to_string(game.getKillCount());
    drawText(killsText, 10, 70, 16);

    std::string repairText = "[1] Repair (" + std::to_string(game.getRepairCost()) + " kills)";
    drawText(repairText, 10, 100, 16);

    std::string turretText = "[2] Turret (" + std::to_string(game.getTurretCost()) + " kills) "
                             + std::to_string(game.getTurretCount()) + "/" + std::to_string(game.getMaxTurrets());
    drawText(turretText, 10, 125, 16);

    std::string waveText = "Wave: " + std::to_string(game.getCurrentWave());
    drawText(waveText, 10, 150, 16);

    _window.display();
}
