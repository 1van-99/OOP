#include "Game.h"
#include "entities/FastMob.h"
#include "entities/TankMob.h"

#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <limits>

namespace {
    constexpr float MAP_WIDTH = 3000.0f;
    constexpr float MAP_HEIGHT = 3000.0f;
    constexpr float SPAWN_RADIUS = 1000.0f;
    constexpr float SPAWN_RADIUS_SQ = SPAWN_RADIUS * SPAWN_RADIUS;
    constexpr int SPAWN_MAX_ATTEMPTS = 10;
    constexpr float BASE_SAFE_RADIUS = 300.0f;

    constexpr float BASE_SIZE = 100.0f;
    constexpr int BASE_HP = 2000;
    constexpr float BASE_X = 1450.0f;
    constexpr float BASE_Y = 1450.0f;

    constexpr float PLAYER_SIZE = 20.0f;
    constexpr float PLAYER_SPEED = 200.0f;
    constexpr float PLAYER_ATTACK_RANGE = 70.0f;
    constexpr int PLAYER_DAMAGE = 10;
    constexpr int PLAYER_HP = 100;
    constexpr float PLAYER_RESPAWN_TIME = 3.0f;

    constexpr int BASIC_MOB_HP = 30;
    constexpr float BASIC_MOB_SIZE = 20.0f;
    constexpr float BASIC_MOB_SPEED = 80.0f;
    constexpr float BASIC_MOB_ATTACK_RANGE = 0.0f;
    constexpr int BASIC_MOB_DAMAGE = 10;

    constexpr int FAST_MOB_HP = 15;
    constexpr float FAST_MOB_SIZE = 16.0f;
    constexpr float FAST_MOB_SPEED = 150.0f;
    constexpr float FAST_MOB_ATTACK_RANGE = 0.0f;
    constexpr int FAST_MOB_DAMAGE = 5;

    constexpr int TANK_MOB_HP = 100;
    constexpr float TANK_MOB_SIZE = 28.0f;
    constexpr float TANK_MOB_SPEED = 40.0f;
    constexpr float TANK_MOB_ATTACK_RANGE = 0.0f;
    constexpr int TANK_MOB_DAMAGE = 20;

    constexpr float KNOCKBACK_FORCE = 400.0f;

    constexpr float PROJECTILE_SIZE_W = 6.0f;
    constexpr float PROJECTILE_SIZE_H = 4.0f;
    constexpr float PROJECTILE_SPEED = 600.0f;
    constexpr float PROJECTILE_LIFETIME = 3.0f;
    constexpr int PROJECTILE_DAMAGE = 5;
    constexpr float SHOOT_RANGE = 900.0f;
    constexpr float SHOOT_RANGE_SQ = SHOOT_RANGE * SHOOT_RANGE;

    constexpr int REPAIR_COST = 10;
    constexpr int TURRET_COST = 20;
    constexpr int MAX_TURRETS = 4;
    constexpr float TURRET_SIZE = 30.0f;
    constexpr float TURRET_ATTACK_RANGE = 250.0f;
    constexpr int TURRET_DAMAGE = 5;
    constexpr float TURRET_COOLDOWN = 0.8f;
    constexpr float TURRET_OFFSET = 10.0f;
    constexpr float TURRET_PROJECTILE_SPEED = 600.0f;
    constexpr float TURRET_PROJECTILE_LIFETIME = 1.5f;

    bool aabbCollides(const Entity *a, const Entity *b) {
        return a->getX() <= b->getX() + b->getWidth() && a->getX() + a->getWidth() >= b->getX() && a->getY() <= b->
               getY() +
               b->getHeight() && a->getY() + a->getHeight() >= b->getY();
    }

    bool aabbPenetrates(const Entity *a, const Entity *b) {
        return a->getX() < b->getX() + b->getWidth() && a->getX() + a->getWidth() > b->getX() && a->getY() < b->getY() +
               b->getHeight() && a->getY() + a->getHeight() > b->getY();
    }

    bool rectNearEntity(float x, float y, float w, float h, const Entity *e, float minDist) {
        float dx = std::max({e->getX() - (x + w), x - (e->getX() + e->getWidth()), 0.0f});
        float dy = std::max({e->getY() - (y + h), y - (e->getY() + e->getHeight()), 0.0f});
        return (dx * dx + dy * dy) < (minDist * minDist);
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

    CharacterParams makeMobParams(MobType type) {
        switch (type) {
            case MobType::Fast:
                return CharacterParams{
                    .width = FAST_MOB_SIZE,
                    .height = FAST_MOB_SIZE,
                    .speed = FAST_MOB_SPEED,
                    .hp = FAST_MOB_HP,
                    .attackRange = FAST_MOB_ATTACK_RANGE,
                    .damage = FAST_MOB_DAMAGE
                };
            case MobType::Tank:
                return CharacterParams{
                    .width = TANK_MOB_SIZE,
                    .height = TANK_MOB_SIZE,
                    .speed = TANK_MOB_SPEED,
                    .hp = TANK_MOB_HP,
                    .attackRange = TANK_MOB_ATTACK_RANGE,
                    .damage = TANK_MOB_DAMAGE
                };
            case MobType::Basic:
                return CharacterParams{
                    .width = BASIC_MOB_SIZE,
                    .height = BASIC_MOB_SIZE,
                    .speed = BASIC_MOB_SPEED,
                    .hp = BASIC_MOB_HP,
                    .attackRange = BASIC_MOB_ATTACK_RANGE,
                    .damage = BASIC_MOB_DAMAGE
                };
            default:
                return CharacterParams{
                    .width = BASIC_MOB_SIZE,
                    .height = BASIC_MOB_SIZE,
                    .speed = BASIC_MOB_SPEED,
                    .hp = BASIC_MOB_HP,
                    .attackRange = BASIC_MOB_ATTACK_RANGE,
                    .damage = BASIC_MOB_DAMAGE
                };
        }
    }
}

Game::Game() {
    _base = std::make_unique<Base>(BASE_X, BASE_Y, BASE_SIZE, BASE_SIZE, BASE_HP);

    float px = BASE_X + BASE_SIZE / 2.0f - PLAYER_SIZE / 2.0f;
    float py = BASE_Y + BASE_SIZE / 2.0f - PLAYER_SIZE / 2.0f;
    _player = std::make_unique<Player>(px, py, CharacterParams{
        .width = PLAYER_SIZE,
        .height = PLAYER_SIZE,
        .speed = PLAYER_SPEED,
        .hp = PLAYER_HP,
        .attackRange = PLAYER_ATTACK_RANGE,
        .damage = PLAYER_DAMAGE
    });
}

void Game::update(float deltaTime) {
    if (_gameOver) {
        return;
    }

    int aliveMobsCount = 0;
    for (const auto &mob: _mobs) {
        if (mob->isAlive()) {
            ++aliveMobsCount;
        }
    }

    _waveManager.update(deltaTime, aliveMobsCount);

    if (_waveManager.hasPendingSpawn()) {
        spawnMob(_waveManager.getPendingMobType());
        _waveManager.clearPendingSpawn();
    }

    if (_player != nullptr) {
        _player->update(deltaTime);
    }

    if (_base != nullptr) {
        _base->update(deltaTime);
    }

    for (auto &mob: _mobs) {
        float oldX = mob->getX();
        float oldY = mob->getY();
        mob->update(deltaTime);

        if (_base != nullptr) {
            resolveMobBaseCollision(mob.get(), oldX, oldY);
        }
    }

    for (auto &turret: _turrets) {
        turret->update(deltaTime);
    }

    for (auto &proj: _projectiles) {
        proj->update(deltaTime);
    }

    clampPlayerToMap();

    updateTurrets();

    handleProjectileCollisions();

    handleMobAttack();

    handlePlayerDeathAndRespawn(deltaTime);

    removeDeadEntities();

    if (_base != nullptr && !_base->isAlive()) {
        _gameOver = true;
    }
}

const Base *Game::getBase() const {
    return _base.get();
}

const Player *Game::getPlayer() const {
    return _player.get();
}

const std::vector<std::unique_ptr<Mob>>& Game::getMobs() const {
    return _mobs;
}

const std::vector<std::unique_ptr<Turret>>& Game::getTurrets() const {
    return _turrets;
}

const std::vector<std::unique_ptr<Projectile>>& Game::getProjectiles() const {
    return _projectiles;
}

int Game::getKillCount() const {
    return _killCount;
}

int Game::getTurretCount() const {
    return _turretCount;
}

int Game::getRepairCost() const {
    return REPAIR_COST;
}

int Game::getTurretCost() const {
    return TURRET_COST;
}

int Game::getMaxTurrets() const {
    return MAX_TURRETS;
}

float Game::getMapHeight() const {
    return MAP_HEIGHT;
}

float Game::getMapWidth() const {
    return MAP_WIDTH;
}

int Game::getCurrentWave() const {
    return _waveManager.getCurrentWave();
}

Player *Game::getPlayerForInput() const {
    return _player.get();
}

bool Game::isGameOver() const {
    return _gameOver;
}

void Game::spawnMob(MobType type) {
    CharacterParams params = makeMobParams(type);
    float mobSize = params.width;

    float playerCx = _player->getX() + _player->getWidth() / 2.0f;
    float playerCy = _player->getY() + _player->getHeight() / 2.0f;

    int mapW = static_cast<int>(MAP_WIDTH - mobSize);
    int mapH = static_cast<int>(MAP_HEIGHT - mobSize);

    float spawnX = 0.0f;
    float spawnY = 0.0f;
    bool success = false;

    // --- Попытка 1: случайная точка внутри карты ---
    for (int i = 0; i < SPAWN_MAX_ATTEMPTS && !success; ++i) {
        auto candidateX = static_cast<float>(std::rand() % mapW);
        auto candidateY = static_cast<float>(std::rand() % mapH);

        // Проверка 1: далеко от игрока
        float dx = (candidateX + mobSize / 2.0f) - playerCx;
        float dy = (candidateY + mobSize / 2.0f) - playerCy;
        if (dx * dx + dy * dy < SPAWN_RADIUS_SQ) continue;

        // Проверка 2: не близко к базе (включая «внутри базы»)
        if (rectNearEntity(candidateX, candidateY, mobSize, mobSize, _base.get(), BASE_SAFE_RADIUS)) continue;

        spawnX = candidateX;
        spawnY = candidateY;
        success = true;
    }

    // --- Попытка 2: противоположная сторона карты ---
    if (!success) {
        float centerX = MAP_WIDTH / 2.0f;
        float centerY = MAP_HEIGHT / 2.0f;

        int halfSpan = static_cast<int>(MAP_WIDTH / 2.0f);
        int quarterOffset = static_cast<int>(MAP_WIDTH / 4.0f);
        auto midX = static_cast<float>((std::rand() % halfSpan) + quarterOffset);

        halfSpan = static_cast<int>(MAP_HEIGHT / 2.0f);
        quarterOffset = static_cast<int>(MAP_HEIGHT / 4.0f);
        auto midY = static_cast<float>((std::rand() % halfSpan) + quarterOffset);

        if (std::rand() % 2 == 0) {
            if (playerCx < centerX) {
                spawnX = MAP_WIDTH - mobSize;
            } else {
                spawnX = 0.0f;
            }
            spawnY = midY;
        } else {
            spawnX = midX;
            if (playerCy < centerY) {
                spawnY = MAP_HEIGHT - mobSize;
            } else {
                spawnY = 0.0f;
            }
        }
    }

    std::unique_ptr<Mob> mob;
    if (type == MobType::Fast) {
        mob = std::make_unique<FastMob>(spawnX, spawnY, params);
    } else if (type == MobType::Tank) {
        mob = std::make_unique<TankMob>(spawnX, spawnY, params);
    } else {
        mob = std::make_unique<Mob>(spawnX, spawnY, params);
    }

    mob->setTarget(BASE_X + BASE_SIZE / 2.0f, BASE_Y + BASE_SIZE / 2.0f);
    _mobs.push_back(std::move(mob));
}

void Game::playerMeleeAttack() {
    if (_player == nullptr) return;
    if (!_player->isAlive() || !_player->canMeleeAttack()) return;
    _player->resetMeleeCooldown();

    for (auto &mob: _mobs) {
        if (!mob->isAlive()) continue;

        float distSq = distanceSquaredBetweenCenters(_player.get(), mob.get());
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

Mob *Game::findMostDangerousMob(const Entity *shooter, float rangeSq) const {
    if (shooter == nullptr) return nullptr;

    Mob *best = nullptr;
    float bestDistToBaseSq = std::numeric_limits<float>::max();

    for (auto &mob: _mobs) {
        if (!mob->isAlive()) continue;

        float distToShooterSq = distanceSquaredBetweenCenters(shooter, mob.get());
        if (distToShooterSq > rangeSq) continue;

        float distToBaseSq = distanceSquaredBetweenCenters(_base.get(), mob.get());
        if (distToBaseSq < bestDistToBaseSq) {
            bestDistToBaseSq = distToBaseSq;
            best = mob.get();
        }
    }
    return best;
}

void Game::playerShootAttack() {
    if (_player == nullptr) return;
    if (!_player->isAlive() || !_player->canShoot()) return;

    Mob *target = findMostDangerousMob(_player.get(), SHOOT_RANGE_SQ);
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
    _projectiles.push_back(std::move(projectile));
}

void Game::repairBase() {
    if (_base == nullptr) return;
    if (_killCount < REPAIR_COST) return;
    if (_base->isFullHp()) return;

    _base->restoreFullHp();
    _killCount -= REPAIR_COST;
}

void Game::buildTurret() {
    if (_turretCount >= MAX_TURRETS) return;
    if (_killCount < TURRET_COST) return;

    float turretX = 0.0f;
    float turretY = 0.0f;

    switch (_turretCount) {
        case 0: // TL
            turretX = BASE_X + TURRET_OFFSET;
            turretY = BASE_Y + TURRET_OFFSET;
            break;
        case 1: // TR
            turretX = BASE_X + BASE_SIZE - TURRET_OFFSET - TURRET_SIZE;
            turretY = BASE_Y + TURRET_OFFSET;
            break;
        case 2: // BR
            turretX = BASE_X + BASE_SIZE - TURRET_OFFSET - TURRET_SIZE;
            turretY = BASE_Y + BASE_SIZE - TURRET_OFFSET - TURRET_SIZE;
            break;
        case 3: // BL
            turretX = BASE_X + TURRET_OFFSET;
            turretY = BASE_Y + BASE_SIZE - TURRET_OFFSET - TURRET_SIZE;
            break;
        default:
            return;
    }

    auto turret = std::make_unique<Turret>(turretX, turretY, TURRET_SIZE, TURRET_SIZE,
                                           TURRET_ATTACK_RANGE, TURRET_DAMAGE, TURRET_COOLDOWN);
    _turrets.push_back(std::move(turret));

    ++_turretCount;
    _killCount -= TURRET_COST;
}

void Game::updateTurrets() {
    for (auto &turret: _turrets) {
        if (!turret->canShoot()) continue;

        Mob *target = findMostDangerousMob(turret.get(), turret->getAttackRangeSquared());
        if (target == nullptr) continue;

        float cxT = turret->getX() + turret->getWidth() / 2.0f;
        float cyT = turret->getY() + turret->getHeight() / 2.0f;
        float cxM = target->getX() + target->getWidth() / 2.0f;
        float cyM = target->getY() + target->getHeight() / 2.0f;

        float dx = cxM - cxT;
        float dy = cyM - cyT;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist == 0.0f) continue;

        float vx = (dx / dist) * TURRET_PROJECTILE_SPEED;
        float vy = (dy / dist) * TURRET_PROJECTILE_SPEED;

        float projX = cxT - PROJECTILE_SIZE_W / 2.0f;
        float projY = cyT - PROJECTILE_SIZE_H / 2.0f;

        auto projectile = std::make_unique<Projectile>(
            projX, projY, PROJECTILE_SIZE_W, PROJECTILE_SIZE_H,
            vx, vy, turret->getDamage(), TURRET_PROJECTILE_LIFETIME);

        _projectiles.push_back(std::move(projectile));
        turret->resetShootCooldown();
    }
}

void Game::handleProjectileCollisions() {
    for (auto &proj: _projectiles) {
        if (!proj->isAlive()) continue;

        for (auto &mob: _mobs) {
            if (!mob->isAlive()) continue;

            if (aabbCollides(proj.get(), mob.get())) {
                mob->takeDamage(proj->getDamage());
                proj->destroy();
                break;
            }
        }
    }
}

void Game::resolveMobBaseCollision(Mob *mob, float oldX, float oldY) {
    if (!aabbPenetrates(mob, _base.get())) {
        return;
    }

    float vx = mob->getX() - oldX;
    float vy = mob->getY() - oldY;

    if (vx != 0.0f) {
        mob->setPosition(oldX + vx, oldY);
        if (aabbPenetrates(mob, _base.get())) {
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
        if (aabbPenetrates(mob, _base.get())) {
            if (vy > 0.0f) {
                mob->setPosition(mob->getX(), _base->getY() - mob->getHeight());
            } else if (vy < 0.0f) {
                mob->setPosition(mob->getX(), _base->getY() + _base->getHeight());
            }
        }
    }
}

void Game::clampPlayerToMap() {
    if (_player == nullptr) return;

    float px = _player->getX();
    float py = _player->getY();
    float maxX = MAP_WIDTH - _player->getWidth();
    float maxY = MAP_HEIGHT - _player->getHeight();

    if (px < 0.0f) {
        px = 0.0f;
    }
    if (px > maxX) {
        px = maxX;
    }
    if (py < 0.0f) {
        py = 0.0f;
    }
    if (py > maxY) {
        py = maxY;
    }
    _player->setPosition(px, py);
}

void Game::handleMobAttack() {
    for (auto &mob: _mobs) {
        if (!mob->isAlive()) continue;
        if (!mob->canAttack()) continue;

        if (aabbCollides(_base.get(), mob.get())) {
            _base->takeDamage(mob->getDamage());
            mob->resetAttackCooldown();
        } else if (_player != nullptr && _player->isAlive() && aabbCollides(_player.get(), mob.get())) {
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
    for (const auto &mob: _mobs) {
        if (!mob->isAlive()) {
            ++_killCount;
        }
    }

    _mobs.erase(std::remove_if(_mobs.begin(), _mobs.end(), [](const auto &mob) {
        return !mob->isAlive();
    }),
    _mobs.end());

    _projectiles.erase(std::remove_if(_projectiles.begin(), _projectiles.end(), [](const auto &proj) {
        return !proj->isAlive();
    }),
    _projectiles.end());
}
