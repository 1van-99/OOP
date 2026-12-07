#include "Mob.h"

#include <cmath>

namespace {
    constexpr float FRICTION = 1200.0f;
    constexpr float KNOCKBACK_SQ_MINIMUM = 1.0f;
}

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

    float moveVx = 0.0f;
    float moveVy = 0.0f;
    if (dist > 0.0f) {
        moveVx = (dx / dist) * getSpeed();
        moveVy = (dy / dist) * getSpeed();
    }

    float totalVx = moveVx + _knockbackX;
    float totalVy = moveVy + _knockbackY;
    moveBy(totalVx * deltaTime, totalVy * deltaTime);

    float frictionFall = FRICTION * deltaTime;

    if (_knockbackX > 0.0f) {
        _knockbackX -= frictionFall;
        if (_knockbackX < 0.0f) {
            _knockbackX = 0.0f;
        }
    } else if (_knockbackX < 0.0f) {
        _knockbackX += frictionFall;
        if (_knockbackX > 0.0f) {
            _knockbackX = 0.0f;
        }
    }

    if (_knockbackY > 0.0f) {
        _knockbackY -= frictionFall;
        if (_knockbackY < 0.0f) {
            _knockbackY = 0.0f;
        }
    } else if (_knockbackY < 0.0f) {
        _knockbackY += frictionFall;
        if (_knockbackY > 0.0f) {
            _knockbackY = 0.0f;
        }
    }

    float kSq = _knockbackX * _knockbackX + _knockbackY * _knockbackY;
    if (kSq < KNOCKBACK_SQ_MINIMUM) {
        _knockbackX = 0.0f;
        _knockbackY = 0.0f;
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

void Mob::applyKnockback(float dx, float dy) {
    _knockbackX = dx;
    _knockbackY = dy;
}
