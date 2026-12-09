#include "Game.h"

#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <limits>

namespace {
    constexpr float WINDOW_WIDTH = 1600.0f;
    constexpr float WINDOW_HEIGHT = 900.0f;
    constexpr float SPAWN_MARGIN = 50.0f; //насколько за краем окна спавнить моба

    constexpr float BASE_SIZE = 100.0f;
    constexpr int BASE_HP = 2000;
    constexpr float BASE_X = 750.0f;
    constexpr float BASE_Y = 400.0f;

    constexpr float PLAYER_SIZE = 20.0f;
    constexpr float PLAYER_SPEED = 200.0f;
    constexpr float PLAYER_ATTACK_RANGE = 70.0f;
    constexpr int PLAYER_DAMAGE = 10;
    constexpr int PLAYER_HP = 100;
    constexpr float PLAYER_RESPAWN_TIME = 3.0f;

    constexpr float MOB_SIZE = 20.0f;
    constexpr float MOB_SPEED = 80.0f;
    constexpr int MOB_HP = 30;
    constexpr float MOB_ATTACK_RANGE = 0.0f;
    constexpr int MOB_DAMAGE = 10;

    constexpr float KNOCKBACK_FORCE = 400.0f;

    constexpr float PROJECTILE_SIZE_W = 6.0f;
    constexpr float PROJECTILE_SIZE_H = 4.0f;
    constexpr float PROJECTILE_SPEED = 600.0f;
    constexpr float PROJECTILE_LIFETIME = 3.0f;
    constexpr int PROJECTILE_DAMAGE = 5;
    constexpr float SHOOT_RANGE = 900.0f;
    constexpr float SHOOT_RANGE_SQ = SHOOT_RANGE * SHOOT_RANGE;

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

    _mobSpawnTimer += deltaTime;
    if (_mobSpawnTimer >= _mobSpawnInterval) {
        spawnMob();
        _mobSpawnTimer = 0.0f;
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

    handleProjectileCollisions();

    handleMobAttack();

    handlePlayerDeathAndRespawn(deltaTime);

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

int Game::getKillCount() const {
    return _killCount;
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

Mob *Game::findMostDangerousMob() const {
    if (_player == nullptr) return nullptr;

    Mob *best = nullptr;
    float bestDistToBaseSq = std::numeric_limits<float>::max();

    for (auto &e: _entities) {
        auto *mob = dynamic_cast<Mob *>(e.get());
        if (mob == nullptr) continue;
        if (!mob->isAlive()) continue;

        float distToPlayerSq = distanceSquaredBetweenCenters(_player, mob);
        if (distToPlayerSq > SHOOT_RANGE_SQ) continue;

        float distToBaseSq = distanceSquaredBetweenCenters(_base, mob);
        if (distToBaseSq < bestDistToBaseSq) {
            bestDistToBaseSq = distToBaseSq;
            best = mob;
        }
    }
    return best;
}

void Game::playerShootAttack() {
    if (_player == nullptr) return;
    if (!_player->isAlive() || !_player->canShoot()) return;

    Mob *target = findMostDangerousMob();
    if (target == nullptr) return;

    _player->resetShootCooldown();

    float cxP = _player->getX() + _player->getWidth() / 2.0f;
    float cyP = _player->getY() + _player->getHeight() / 2.0f;
    float cxM = target->getX() + target->getWidth() / 2.0f;
    float cyM = target->getY() + target->getHeight() / 2.0f;

    float dx = cxM - cxP;
    float dy = cyM - cyP;
    float dist = std::sqrt(dx * dx + dy * dy);

    if (dist == 0.0f) {
        target->takeDamage(PROJECTILE_DAMAGE); //Если игрок и моб в одной точке, просто наносим урон
        return;
    }

    float vx = (dx / dist) * PROJECTILE_SPEED;
    float vy = (dy / dist) * PROJECTILE_SPEED;

    float projX = cxP - PROJECTILE_SIZE_W / 2.0f;
    float projY = cyP - PROJECTILE_SIZE_H / 2.0f;

    auto projectile = std::make_unique<Projectile>(projX, projY, PROJECTILE_SIZE_W, PROJECTILE_SIZE_H, vx, vy,
                                                   PROJECTILE_DAMAGE, PROJECTILE_LIFETIME);
    _entities.push_back(std::move(projectile));
}

void Game::handleProjectileCollisions() {
    for (auto &e: _entities) {
        auto *projectile = dynamic_cast<Projectile *>(e.get());
        if (projectile == nullptr) continue;
        if (!projectile->isAlive()) continue;

        for (auto &other: _entities) {
            auto *mob = dynamic_cast<Mob *>(other.get());
            if (mob == nullptr) continue;
            if (!mob->isAlive()) continue;

            if (aabbCollides(projectile, mob)) {
                mob->takeDamage(projectile->getDamage());
                projectile->destroy();
                break;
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

void Game::handleMobAttack() {
    for (auto &e: _entities) {
        auto *mob = dynamic_cast<Mob *>(e.get());
        if (mob == nullptr) continue;
        if (!mob->isAlive()) continue;
        if (!mob->canAttack()) continue;

        if (aabbCollides(_base, mob)) {
            _base->takeDamage(mob->getDamage());
            mob->resetAttackCooldown();
        } else if (_player != nullptr && _player->isAlive() && aabbCollides(_player, mob)) {
            _player->takeDamage(mob->getDamage());
            mob->resetAttackCooldown();
        }
    }
}

void Game::handlePlayerDeathAndRespawn(float deltaTime) {
    if (_player == nullptr) return;

    if (!_player->isAlive() && _playerRespawnTimer <= 0.0f) {
        _killCount = 0;
        _playerRespawnTimer = PLAYER_RESPAWN_TIME;
        return;
    }

    if (_playerRespawnTimer > 0.0f) {
        _playerRespawnTimer -= deltaTime;
        if (_playerRespawnTimer <= 0.0f) {
            _playerRespawnTimer = 0.0f;
            float px = BASE_X + BASE_SIZE / 2.0f - PLAYER_SIZE / 2.0f;
            float py = BASE_Y + BASE_SIZE / 2.0f - PLAYER_SIZE / 2.0f;
            _player->respawn(px, py);
        }
    }
}

void Game::removeDeadEntities() {
    //TODO: считать мобов, которые умирают именно от руки игрока. (Пока все умирают таким образом).
    for (auto& e : _entities) {
        auto *mob = dynamic_cast<Mob*>(e.get());
        if (mob != nullptr && !mob->isAlive()) {
            ++_killCount;
        }
    }

    _entities.erase(
        std::remove_if(_entities.begin(), _entities.end(), [this](const auto &e) {
            return e.get() != _player && e.get() != _base && !e->isAlive();
        }), _entities.end()
    );
}
