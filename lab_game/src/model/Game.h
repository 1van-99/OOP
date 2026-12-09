#pragma once

#include <vector>
#include <memory>
#include "entities/Base.h"
#include "entities/Entity.h"
#include "entities/Player.h"
#include "entities/Mob.h"
#include "entities/Projectile.h"

class Game {
    std::vector<std::unique_ptr<Entity> > _entities;

    Player *_player = nullptr;
    Base *_base = nullptr;

    float _mobSpawnTimer = 0.0f;
    float _mobSpawnInterval = 3.0f;
    int _killCount = 0;
    float _playerRespawnTimer = 0.0f;
    bool _gameOver = false;

public:
    Game();

    void update(float deltaTime);

    const std::vector<std::unique_ptr<Entity> > &getEntities() const;

    const Base *getBase() const;

    const Player *getPlayer() const;

    int getKillCount() const;

    float getMapWidth() const;

    float getMapHeight() const;

    Player *getPlayerForInput() const;

    void playerMeleeAttack();

    void playerShootAttack();

    bool isGameOver() const;

private:
    void spawnMob();

    void resolveMobBaseCollision(Mob *mob, float oldX, float oldY);

    void clampPlayerToMap();

    Mob *findMostDangerousMob() const;

    void handleProjectileCollisions();

    void handleMobAttack();

    void handlePlayerDeathAndRespawn(float deltaTime);

    void removeDeadEntities();
};
