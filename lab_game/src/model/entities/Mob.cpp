#include "Mob.h"

#include <cmath>
#include <algorithm>

namespace {
    constexpr float FRICTION = 1200.0f;
    constexpr float KNOCKBACK_SQ_MINIMUM = 1.0f;
    constexpr float SLOW_MIN_RATIO = 0.2f;

    float applyFriction(float curr_knockback, float frictionFall) {
        if (curr_knockback > 0.0f) return std::max(0.0f, curr_knockback - frictionFall);
        if (curr_knockback < 0.0f) return std::min(0.0f, curr_knockback + frictionFall);
        return 0.0f;
    }
}

void Mob::setTarget(float x, float y) {
    _targetX = x;
    _targetY = y;
}

float Mob::getEffectiveSpeed() const {
    float factor = getHpRatio();

    if (factor < SLOW_MIN_RATIO) {
        factor = SLOW_MIN_RATIO;
    }

    return getSpeed() * factor;
}

void Mob::knockbackUpdate(float frictionFall) {
    _knockbackX = applyFriction(_knockbackX, frictionFall);
    _knockbackY = applyFriction(_knockbackY, frictionFall);

    float kSq = _knockbackX * _knockbackX + _knockbackY * _knockbackY;
    if (kSq < KNOCKBACK_SQ_MINIMUM) {
        _knockbackX = 0.0f;
        _knockbackY = 0.0f;
    }
}

std::pair<float, float> Mob::getMovementVector() const {
    float cx = getX() + getWidth() / 2.0f;
    float cy = getY() + getHeight() / 2.0f;
    float dx = _targetX - cx;
    float dy = _targetY - cy;
    float dist = std::sqrt(dx * dx + dy * dy);

    float moveVx = 0.0f;
    float moveVy = 0.0f;
    if (dist > 0.0f) {
        float effSpeed = getEffectiveSpeed();
        moveVx = (dx / dist) * effSpeed;
        moveVy = (dy / dist) * effSpeed;
    }

    float totalVx = moveVx + _knockbackX;
    float totalVy = moveVy + _knockbackY;
    return std::pair{totalVx, totalVy};
}


void Mob::update(float deltaTime) {
    if (!isAlive()) return;
    auto speedVector = getMovementVector();
    moveBy(speedVector.first * deltaTime, speedVector.second * deltaTime);

    float frictionFall = FRICTION * deltaTime;
    knockbackUpdate(frictionFall);

    _attackCooldown -= deltaTime;
    if (_attackCooldown < 0.0f) {
        _attackCooldown = 0.0f;
    }
}

bool Mob::canAttack() const {
    return _attackCooldown <= 0.0f;
}

void Mob::resetAttackCooldown() {
    _attackCooldown = _attackCooldownMax;
}

void Mob::applyKnockback(float dx, float dy) {
    _knockbackX = dx;
    _knockbackY = dy;
}
