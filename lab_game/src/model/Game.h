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

    float _spawnTimer = 0.0f;
    float _spawnInterval = 3.0f;
    bool _gameOver = false;

public:
    Game();

    void update(float deltaTime);

    const std::vector<std::unique_ptr<Entity> > &getEntities() const;

    const Base *getBase() const;

    const Player *getPlayer() const;

    Player *getPlayerForInput() const;

    void playerMeleeAttack();

    void playerShootAttack();

    bool isGameOver() const;

private:
    void spawnMob();

    void resolveMobBaseCollision(Mob *mob, float oldX, float oldY);

    Mob *findMostDangerousMob() const;

    void handleProjectileCollisions();

    void handleMobBaseCollisions();

    void removeDeadEntities();
};
