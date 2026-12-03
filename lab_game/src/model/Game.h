#pragma once

#include <vector>
#include <memory>
#include "entities/Base.h"
#include "entities/Entity.h"
#include "entities/Player.h"

class Game {
    std::vector<std::unique_ptr<Entity> > _entities;

    Player *_player = nullptr;
    Base *_base = nullptr;

    float _spawnTimer = 0.0f;
    float _spawnInterval = 2.0f;
    bool _gameOver = false;

public:
    Game();

    void update(float deltaTime);

    const std::vector<std::unique_ptr<Entity> > &getEntities() const;

    const Base *getBase() const;

    bool isGameOver() const;

    Player *getPlayerForInput() const;

private:
    void spawnMob();

    void handleCollisions();

    void removeDeadEntities();
};
