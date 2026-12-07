#include "Game.h"

#include <algorithm>
#include <cstdlib>
#include <cmath>
#include "entities/Mob.h"

namespace {
    constexpr float WINDOW_WIDTH = 1600.0f;
    constexpr float WINDOW_HEIGHT = 900.0f;
    constexpr float SPAWN_MARGIN = 50.0f; //насколько за краем окна спавнить моба

    constexpr float BASE_SIZE = 100.0f;
    constexpr int BASE_HP = 1000;
    constexpr float BASE_X = 750.0f;
    constexpr float BASE_Y = 400.0f;

    constexpr float PLAYER_SIZE = 20.0f;
    constexpr float PLAYER_SPEED = 200.0f;
    constexpr float PLAYER_ATTACK_RANGE = 70.0f;
    constexpr int PLAYER_DAMAGE = 10;
    constexpr int PLAYER_HP = 100;

    constexpr float MOB_SIZE = 20.0f;
    constexpr float MOB_SPEED = 80.0f;
    constexpr int MOB_HP = 100;
    constexpr float MOB_ATTACK_RANGE = 0.0f;
    constexpr int MOB_DAMAGE = 1;

    constexpr float KNOCKBACK_FORCE = 400.0f;

    bool aabbCollides(const Entity *a, const Entity *b) {
        return a->getX() <= b->getX() + b->getWidth() && a->getX() + a->getWidth() >= b->getX() && a->getY() <= b->
               getY() +
               b->getHeight() && a->getY() + a->getHeight() >= b->getY();
    }

    bool aabbPenetrates(const Entity *a, const Entity *b) {
        return a->getX() < b->getX() + b->getWidth() && a->getX() + a->getWidth() > b->getX() && a->getY() < b->getY() +
               b->getHeight() && a->getY() + a->getHeight() > b->getY();
    }

    float distanceSquaredBetweenCenters(const Entity *a, const Entity *b) {
        float cxA = a->getX() + a->getWidth() / 2;
        float cyA = a->getY() + a->getHeight() / 2;
        float cxB = b->getX() + b->getWidth() / 2;
        float cyB = b->getY() + b->getHeight() / 2;
        float dx = cxA - cxB;
        float dy = cyA - cyB;
        return dx * dx + dy * dy;
    }
}

Game::Game() {
    auto base = std::make_unique<Base>(BASE_X, BASE_Y, BASE_SIZE, BASE_SIZE, BASE_HP);
    _base = base.get();
    _entities.push_back(std::move(base));

    float px = BASE_X + BASE_SIZE / 2.0f - PLAYER_SIZE / 2.0f;
    float py = BASE_Y + BASE_SIZE / 2.0f - PLAYER_SIZE / 2.0f;
    auto player = std::make_unique<Player>(px, py, PLAYER_SIZE, PLAYER_SIZE, PLAYER_SPEED, PLAYER_HP,
                                           PLAYER_ATTACK_RANGE, PLAYER_DAMAGE);
    _player = player.get();
    _entities.push_back(std::move(player));
}

void Game::update(float deltaTime) {
    if (_gameOver) {
        return;
    }

    _spawnTimer += deltaTime;
    if (_spawnTimer >= _spawnInterval) {
        spawnMob();
        _spawnTimer = 0.0f;
    }

    for (auto &e: _entities) {
        float oldX = e->getX();
        float oldY = e->getY();
        e->update(deltaTime);

        auto *mob = dynamic_cast<Mob *>(e.get());
        if (mob != nullptr) {
            resolveMobBaseCollision(mob, oldX, oldY);
        }
    }

    handleCollisions();

    removeDeadEntities();

    if (!_base->isAlive()) {
        _gameOver = true;
    }
}

const std::vector<std::unique_ptr<Entity> > &Game::getEntities() const {
    return _entities;
}

const Base *Game::getBase() const {
    return _base;
}

const Player *Game::getPlayer() const {
    return _player;
}

Player *Game::getPlayerForInput() const {
    return _player;
}

bool Game::isGameOver() const {
    return _gameOver;
}

void Game::spawnMob() {
    int side = std::rand() % 4;
    float spawnX = 0.0f;
    float spawnY = 0.0f;

    if (side == 0) {
        spawnX = std::rand() % static_cast<int>(WINDOW_WIDTH);
        spawnY = -SPAWN_MARGIN;
    } else if (side == 1) {
        spawnX = WINDOW_WIDTH + SPAWN_MARGIN;
        spawnY = std::rand() % static_cast<int>(WINDOW_HEIGHT);
    } else if (side == 2) {
        spawnX = std::rand() % static_cast<int>(WINDOW_WIDTH);
        spawnY = WINDOW_HEIGHT + SPAWN_MARGIN;
    } else {
        spawnX = -SPAWN_MARGIN;
        spawnY = std::rand() % static_cast<int>(WINDOW_HEIGHT);
    }

    auto mob = std::make_unique<Mob>(spawnX, spawnY, MOB_SIZE, MOB_SIZE, MOB_SPEED, MOB_HP, MOB_ATTACK_RANGE,
                                     MOB_DAMAGE);
    mob->setTarget(BASE_X + BASE_SIZE / 2.0f, BASE_Y + BASE_SIZE / 2.0f);

    _entities.push_back(std::move(mob));
}

void Game::playerMeleeAttack() {
    if (_player == nullptr) return;
    if (!_player->isAlive() || !_player->canMeleeAttack()) return;
    _player->resetMeleeCooldown();

    for (auto &e: _entities) {
        auto *mob = dynamic_cast<Mob *>(e.get());
        if (mob == nullptr) continue;
        if (!mob->isAlive()) continue;

        float distSq = distanceSquaredBetweenCenters(_player, mob);
        if (distSq <= _player->getAttackRangeSquared()) {
            mob->takeDamage(_player->getDamage());

            float cxP = _player->getX() + _player->getWidth() / 2.0f;
            float cyP = _player->getY() + _player->getHeight() / 2.0f;
            float cxM = mob->getX() + mob->getWidth() / 2.0f;
            float cyM = mob->getY() + mob->getHeight() / 2.0f;

            if (cxP == cxM && cyP == cyM) {
                mob->applyKnockback(0.0f, 0.0f);
                continue;
            }

            float kdx = cxM - cxP;
            float kdy = cyM - cyP;
            float kLen = std::sqrt(kdx * kdx + kdy * kdy);

            if (kLen > 0.0f) {
                float nkx = (kdx / kLen) * KNOCKBACK_FORCE;
                float nky = (kdy / kLen) * KNOCKBACK_FORCE;
                mob->applyKnockback(nkx, nky);
            }
        }
    }
}

void Game::resolveMobBaseCollision(Mob *mob, float oldX, float oldY) {
    if (!aabbPenetrates(mob, _base)) {
        return;
    }

    float vx = mob->getX() - oldX;
    float vy = mob->getY() - oldY;

    if (vx != 0.0f) {
        mob->setPosition(oldX + vx, oldY);
        if (aabbPenetrates(mob, _base)) {
            if (vx > 0.0f) {
                mob->setPosition(_base->getX() - mob->getWidth(), mob->getY());
            } else if (vx < 0.0f) {
                mob->setPosition(_base->getX() + _base->getWidth(), mob->getY());
            }
        }
    }

    float curX = mob->getX();

    if (vy != 0.0f) {
        mob->setPosition(curX, oldY + vy);
        if (aabbPenetrates(mob, _base)) {
            if (vy > 0.0f) {
                mob->setPosition(mob->getX(), _base->getY() - mob->getHeight());
            } else if (vy < 0.0f) {
                mob->setPosition(mob->getX(), _base->getY() + _base->getHeight());
            }
        }
    }
}

void Game::handleCollisions() {
    for (auto &e: _entities) {
        auto *mob = dynamic_cast<Mob *>(e.get());
        if (mob == nullptr) continue;
        if (!mob->isAlive()) continue;

        if (aabbCollides(_base, mob) && mob->canAttack()) {
            _base->takeDamage(mob->getDamage());
            mob->resetAttackCooldown();
        }
    }
}

void Game::removeDeadEntities() {
    _entities.erase(
        std::remove_if(_entities.begin(), _entities.end(), [this](const auto &e) {
            return e.get() != _player && e.get() != _base && !e->isAlive();
        }), _entities.end()
    );
}
