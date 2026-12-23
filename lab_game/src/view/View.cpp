#include "View.h"
#include "../model/entities/Mob.h"
#include "../model/entities/Base.h"
#include "../model/entities/Player.h"
#include "../model/entities/Projectile.h"
#include "../model/entities/Turret.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <string_view>

namespace {
    constexpr std::string_view BASE_TEX_FILE = "base.png";
    constexpr std::string_view PLAYER_TEX_FILE = "player.png";
    constexpr std::string_view MOB_BASIC_TEX_FILE = "mob_basic.png";
    constexpr std::string_view MOB_FAST_TEX_FILE = "mob_fast.png";
    constexpr std::string_view MOB_TANK_TEX_FILE = "mob_tank.png";
    constexpr std::string_view TURRET_TEX_FILE = "turret.png";
    constexpr std::string_view PROJECTILE_TEX_FILE = "projectile.png";

    constexpr float PLAYER_VISUAL_SCALE = 3.0f;
    constexpr float MOB_VISUAL_SCALE = 2.7f;
    constexpr float TURRET_VISUAL_SCALE = 1.4f;
    constexpr float PROJECTILE_VISUAL_SCALE = 4.0f;

    const sf::Color BACKGROUND_COLOR(30, 30, 50);
    const sf::Color HP_BAR_BG_COLOR(107, 107, 107);
    const sf::Color BASE_HP_FILL_COLOR(248, 0, 0);
    const sf::Color PLAYER_HP_FILL_COLOR(0, 200, 0);

    constexpr float HP_BAR_WIDTH = 200.0f;
    constexpr float HP_BAR_HEIGHT = 20.0f;
    constexpr unsigned int HUD_FONT_SIZE = 16;

    const sf::Vector2f BASE_BAR_POS{10.0f, 10.0f};
    const sf::Vector2f BASE_TEXT_POS{220.0f, 10.0f};
    const sf::Vector2f PLAYER_BAR_POS{10.0f, 40.0f};
    const sf::Vector2f PLAYER_TEXT_POS{220.0f, 40.0f};

    const sf::Vector2f KILLS_TEXT_POS{10.0f, 70.0f};
    const sf::Vector2f REPAIR_TEXT_POS{10.0f, 100.0f};
    const sf::Vector2f TURRET_TEXT_POS{10.0f, 125.0f};
    const sf::Vector2f WAVE_TEXT_POS{10.0f, 150.0f};

    const std::string BASE_LABEL = "Base";
    const std::string PLAYER_LABEL = "Player";

    sf::Color mobBaseColor(MobType type) {
        switch (type) {
            case MobType::Fast:
                return {255, 165, 0}; // оранжевый
            case MobType::Tank:
                return {150, 0, 0}; // тёмно-красный
            case MobType::Basic:
            default:
                return {255, 0, 0}; // красный
        }
    }

    sf::Color damageTint(float ratio) {
        if (ratio > 0.67f) {
            return sf::Color::White;
        }
        if (ratio > 0.33f) {
            return {255, 200, 200};
        }
        return {255, 130, 130};
    }

    void loadTexture(sf::Texture &tex, std::string_view fileName) {
        std::string path = std::string(ASSETS_DIR) + "/" + std::string(fileName);
        if (!tex.loadFromFile(path)) {
            std::cout << "Warning: texture not loaded from " << path << std::endl;
        }
        tex.setSmooth(true);
    }

    void drawEntity(sf::RenderWindow &window,
                    const Entity &e,
                    const sf::Texture &tex,
                    sf::Color spriteColor,
                    sf::Color fallbackColor,
                    float visualScale = 1.0f) {
        float w = e.getWidth() * visualScale;
        float h = e.getHeight() * visualScale;
        float x = e.getX() - (w - e.getWidth()) * 0.5f;
        float y = e.getY() - (h - e.getHeight()) * 0.5f;

        if (tex.getSize().x == 0 || tex.getSize().y == 0) {
            sf::RectangleShape rect({w, h});
            rect.setPosition({x, y});
            rect.setFillColor(fallbackColor);
            window.draw(rect);
            return;
        }

        sf::Sprite sprite(tex);
        sprite.setPosition({x, y});
        sprite.setScale({
            w / static_cast<float>(tex.getSize().x),
            h / static_cast<float>(tex.getSize().y)
        });
        sprite.setColor(spriteColor);
        window.draw(sprite);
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

    loadTexture(_baseTex, BASE_TEX_FILE);
    loadTexture(_playerTex, PLAYER_TEX_FILE);
    loadTexture(_mobBasicTex, MOB_BASIC_TEX_FILE);
    loadTexture(_mobFastTex, MOB_FAST_TEX_FILE);
    loadTexture(_mobTankTex, MOB_TANK_TEX_FILE);
    loadTexture(_turretTex, TURRET_TEX_FILE);
    loadTexture(_projectileTex, PROJECTILE_TEX_FILE);
}

void View::drawText(const std::string &str, float x, float y, unsigned int size) {
    if (!_fontLoaded) return;

    sf::Text text(_font, str, size);
    text.setPosition({x, y});
    text.setFillColor(sf::Color::White);
    _window.draw(text);
}

void View::drawHpBar(sf::Vector2f barPos, sf::Vector2f textPos,
                     float ratio, int hp, int maxHp,
                     const std::string &label, sf::Color fillColor) {
    sf::RectangleShape bg({HP_BAR_WIDTH, HP_BAR_HEIGHT});
    bg.setPosition(barPos);
    bg.setFillColor(HP_BAR_BG_COLOR);
    _window.draw(bg);

    sf::RectangleShape fill({HP_BAR_WIDTH * ratio, HP_BAR_HEIGHT});
    fill.setPosition(barPos);
    fill.setFillColor(fillColor);
    _window.draw(fill);

    std::string str = label + ": " + std::to_string(hp) + "/" + std::to_string(maxHp);
    drawText(str, textPos.x, textPos.y, HUD_FONT_SIZE);
}

void View::setupCam(const Game &game) {
    sf::Vector2u ws = _window.getSize();
    _camera.setSize({static_cast<float>(ws.x), static_cast<float>(ws.y)});

    const Player *player = game.getPlayer();
    const Base *base = game.getBase();
    float targetCx = 0.0f;
    float targetCy = 0.0f;

    if (player->isAlive()) {
        targetCx = player->getX() + player->getWidth() / 2.0f;
        targetCy = player->getY() + player->getHeight() / 2.0f;
    } else {
        targetCx = base->getX() + base->getWidth() / 2.0f;
        targetCy = base->getY() + base->getHeight() / 2.0f;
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
    _window.clear(BACKGROUND_COLOR);

    const Player *player = game.getPlayer();
    const Base *base = game.getBase();

    setupCam(game);

    //База
    if (base->isAlive()) {
        drawEntity(_window, *base, _baseTex, sf::Color::White, sf::Color::Blue);
    }

    // Игрок
    if (player->isAlive()) {
        drawEntity(_window, *player, _playerTex, sf::Color::White, sf::Color::Green, PLAYER_VISUAL_SCALE);
    }

    // Турели
    for (const auto &turret: game.getTurrets()) {
        if (!turret->isAlive()) continue;
        drawEntity(_window, *turret, _turretTex, sf::Color::White, sf::Color(160, 50, 200), TURRET_VISUAL_SCALE);
    }

    // Мобы
    for (const auto &mob: game.getMobs()) {
        if (!mob->isAlive()) continue;

        const sf::Texture *tex = &_mobBasicTex;
        sf::Color fallback = mobBaseColor(MobType::Basic);

        if (mob->getType() == MobType::Fast) {
            tex = &_mobFastTex;
            fallback = mobBaseColor(MobType::Fast);
        } else if (mob->getType() == MobType::Tank) {
            tex = &_mobTankTex;
            fallback = mobBaseColor(MobType::Tank);
        }

        sf::Color tint = damageTint(mob->getHpRatio());
        drawEntity(_window, *mob, *tex, tint, fallback, MOB_VISUAL_SCALE);
    }

    // Снаряды
    for (const auto &proj: game.getProjectiles()) {
        if (!proj->isAlive()) continue;
        drawEntity(_window, *proj, _projectileTex, sf::Color::White, sf::Color::Yellow, PROJECTILE_VISUAL_SCALE);
    }

    _window.setView(_window.getDefaultView());

    drawHpBar(BASE_BAR_POS, BASE_TEXT_POS,
               base->getHpRatio(), base->getHp(), base->getMaxHp(),
               BASE_LABEL, BASE_HP_FILL_COLOR);

    drawHpBar(PLAYER_BAR_POS, PLAYER_TEXT_POS,
              player->getHpRatio(), player->getHp(), player->getMaxHp(),
              PLAYER_LABEL, PLAYER_HP_FILL_COLOR);

    drawText("Kills: " + std::to_string(game.getKillCount()),
             KILLS_TEXT_POS.x, KILLS_TEXT_POS.y, HUD_FONT_SIZE);

    drawText("[1] Repair (" + std::to_string(game.getRepairCost()) + " kills)",
             REPAIR_TEXT_POS.x, REPAIR_TEXT_POS.y, HUD_FONT_SIZE);

    drawText("[2] Turret (" + std::to_string(game.getTurretCost()) + " kills) "
             + std::to_string(game.getTurretCount()) + "/" + std::to_string(game.getMaxTurrets()),
             TURRET_TEXT_POS.x, TURRET_TEXT_POS.y, HUD_FONT_SIZE);

    drawText("Wave: " + std::to_string(game.getCurrentWave()),
             WAVE_TEXT_POS.x, WAVE_TEXT_POS.y, HUD_FONT_SIZE);

    _window.display();
}
