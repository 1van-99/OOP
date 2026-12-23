#pragma once

#include "Mob.h"

class WaveManager {
    enum class State {
        Spawning,
        Waiting
    };

    State _state = State::Spawning;
    int _currentWave = 1;
    int _mobsRemaining = 5;
    float _spawnTimer = 0.0f;
    float _intermissionTimer = 0.0f;
    bool _pendingSpawn = false;
    MobType _pendingMobType = MobType::Basic;

public:
    WaveManager() = default;

    void update(float deltaTime, int aliveMobsCount);

    bool hasPendingSpawn() const;

    MobType getPendingMobType() const;

    void clearPendingSpawn();

    int getCurrentWave() const;

private:
    MobType chooseMobType() const;
};