#include "WaveManager.h"

#include <cstdlib>

namespace {
    constexpr int MOBS_PER_WAVE_BASE = 3;
    constexpr int MOBS_PER_WAVE_GROWTH = 2;
    constexpr float SPAWN_INTERVAL = 0.8f;
    constexpr float INTERMISSION_BASE = 3.0f;
    constexpr float INTERMISSION_GROWTH = 0.3f;
    constexpr int MAX_ALIVE_MOBS_FOR_NEXT_WAVE = 20;
}

void WaveManager::update(float deltaTime, int aliveMobsCount) {
    if (_state == State::Spawning) {
        _spawnTimer -= deltaTime;

        if (_spawnTimer <= 0.0f && _mobsRemaining > 0) {
            _pendingSpawn = true;
            _pendingMobType = chooseMobType();
            --_mobsRemaining;
            _spawnTimer = SPAWN_INTERVAL;
        }

        // Все заспавнены (и последний pending забран Game) — переход к паузе
        if (_mobsRemaining == 0 && !_pendingSpawn) {
            _state = State::Waiting;
            _intermissionTimer = INTERMISSION_BASE + static_cast<float>(_currentWave) * INTERMISSION_GROWTH;
        }
    } else {
        // State::Waiting
        if (_intermissionTimer > 0.0f) {
            _intermissionTimer -= deltaTime;
        }

        // Стоп-кран: переход, только если пауза прошла И живых мобов не больше порога
        if (_intermissionTimer <= 0.0f && aliveMobsCount <= MAX_ALIVE_MOBS_FOR_NEXT_WAVE) {
            ++_currentWave;
            _mobsRemaining = MOBS_PER_WAVE_BASE + _currentWave * MOBS_PER_WAVE_GROWTH;
            _spawnTimer = 0.0f;
            _intermissionTimer = 0.0f;
            _state = State::Spawning;
        }
    }
}

bool WaveManager::hasPendingSpawn() const {
    return _pendingSpawn;
}

MobType WaveManager::getPendingMobType() const {
    return _pendingMobType;
}

void WaveManager::clearPendingSpawn() {
    _pendingSpawn = false;
}

int WaveManager::getCurrentWave() const {
    return _currentWave;
}

MobType WaveManager::chooseMobType() const {
    if (_currentWave <= 2) {
        return MobType::Basic;
    }
    if (_currentWave <= 4) {
        if (std::rand() % 2 == 0) {
            return MobType::Basic;
        }
        return MobType::Fast;
    }

    int r = std::rand() % 3;
    if (r == 0) return MobType::Basic;
    if (r == 1) return MobType::Fast;
    return MobType::Tank;
}
