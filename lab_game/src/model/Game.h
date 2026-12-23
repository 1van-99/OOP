#pragma once

#include <vector>
#include <memory>
#include "entities/Base.h"
#include "entities/Entity.h"
#include "entities/Player.h"
#include "entities/Mob.h"
#include "entities/Projectile.h"
#include "entities/Turret.h"
#include "entities/WaveManager.h"

class Game {
    std::unique_ptr<Base> _base;
    std::unique_ptr<Player> _player;
    std::vector<std::unique_ptr<Mob>> _mobs;
    std::vector<std::unique_ptr<Turret>> _turrets;
    std::vector<std::unique_ptr<Projectile>> _projectiles;
    WaveManager _waveManager;

    int _killCount = 0;
    float _playerRespawnTimer = 0.0f;
    int _turretCount = 0;
    bool _gameOver = false;

public:
    Game();

    void update(float deltaTime);

    const Base *getBase() const;

    const Player *getPlayer() const;

    const std::vector<std::unique_ptr<Mob>>& getMobs() const;

    const std::vector<std::unique_ptr<Turret>>& getTurrets() const;

    const std::vector<std::unique_ptr<Projectile>>& getProjectiles() const;

    int getKillCount() const;

    int getTurretCount() const;

    int getRepairCost() const;

    int getTurretCost() const;

    int getMaxTurrets() const;

    float getMapWidth() const;

    float getMapHeight() const;

    int getCurrentWave() const;

    void setPlayerMovement(float dx, float dy);

    void playerMeleeAttack();

    void playerShootAttack();

    void repairBase();

    void buildTurret();

    bool isGameOver() const;

private:
    void spawnMob(MobType type);

    void resolveMobBaseCollision(Mob *mob, float oldX, float oldY);

    void clampPlayerToMap();

    Mob *findMostDangerousMob(const Entity *shooter, float rangeSq) const;

    void handleProjectileCollisions();

    void updateTurrets();

    void handleMobAttack();

    void handlePlayerDeathAndRespawn(float deltaTime);

    void removeDeadEntities();
};
