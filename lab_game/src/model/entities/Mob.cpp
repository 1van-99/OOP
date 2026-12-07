#include "Mob.h"

#include <cmath>

void Mob::setTarget(float x, float y) {
    _targetX = x;
    _targetY = y;
}

void Mob::update(float deltaTime) {
    float cx = getX() + getWidth() / 2.0f;
    float cy = getY() + getHeight() / 2.0f;
    float dx = _targetX - cx;
    float dy = _targetY - cy;
    float dist = std::sqrt(dx * dx + dy * dy);

    if (dist > 0.0f) {
        float vx = (dx / dist) * getSpeed();
        float vy = (dy / dist) * getSpeed();
        moveBy(vx * deltaTime, vy * deltaTime);
    }

    _attackCooldown -= deltaTime;
    if (_attackCooldown < 0.0f) {
        _attackCooldown = 0.0f;
    }
}

bool Mob::canAttack() const {
    return _attackCooldown <= 0;
}

void Mob::resetAttackCooldown() {
    _attackCooldown = _attackCooldownMax;
}
