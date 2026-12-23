#include "Turret.h"

void Turret::update(float deltaTime) {
    _cooldown -= deltaTime;
    if (_cooldown < 0.0f) {
        _cooldown = 0.0f;
    }
}

bool Turret::canShoot() const {
    return _cooldown <= 0.0f;
}

void Turret::resetShootCooldown() {
    _cooldown = _cooldownMax;
}

float Turret::getAttackRangeSquared() const {
    return _attackRangeSquared;
}

int Turret::getDamage() const {
    return _damage;
}
