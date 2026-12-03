#include "Game.h"

#include <algorithm>

#include "entities/Mob.h"

namespace {
    bool aabbIntersect(const Entity *a, const Entity *b) {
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
    auto player = std::make_unique<Player>(100, 300, 30, 30, 200, 100, 60, 10);
    _player = player.get();
    _entities.push_back(std::move(player));

    auto base = std::make_unique<Base>(20, 250, 50, 100, 30);
    _base = base.get();
    _entities.push_back(std::move(base));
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
        e->update(deltaTime);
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

Player *Game::getPlayerForInput() const {
    return _player;
}

bool Game::isGameOver() const {
    return _gameOver;
}

void Game::spawnMob() {
    auto mob = std::make_unique<Mob>(830, 300, 30, 30, 300, 1, 0, 1);
    _entities.push_back(std::move(mob));
}

void Game::handleCollisions() {
    for (auto &e: _entities) {
        auto *mob = dynamic_cast<Mob *>(e.get());
        if (mob == nullptr) continue;
        if (!mob->isAlive()) continue;

        if (aabbIntersect(_base, mob)) {
            _base->takeDamage(mob->getDamage());
            mob->takeDamage(mob->getHp());
            continue;
        }

        float distSq = distanceSquaredBetweenCenters(_player, mob);
        float rangeSq = _player->getAttackRange() * _player->getAttackRange();
        if (distSq <= rangeSq) {
            mob->takeDamage(mob->getHp());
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
