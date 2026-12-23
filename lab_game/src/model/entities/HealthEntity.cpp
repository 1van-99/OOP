#include "HealthEntity.h"

void HealthEntity::takeDamage(int amount) {
    _hp -= amount;
    if (_hp < 0) {
        _hp = 0;
    }
}

int HealthEntity::getHp() const {
    return _hp;
}

int HealthEntity::getMaxHp() const {
    return _maxHp;
}

bool HealthEntity::isAlive() const {
    return _hp > 0;
}

void HealthEntity::restoreFullHp() {
    _hp = _maxHp;
}

bool HealthEntity::isFullHp() const {
    return _hp >= _maxHp;
}

float HealthEntity::getHpRatio() const {
    if (_maxHp <= 0) {
        return 0.0f;
    }
    return static_cast<float>(_hp) / static_cast<float>(_maxHp);
}
