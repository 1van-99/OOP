#pragma once

#include <utility>
#include <algorithm>
#include "Character.h"

enum class MobType {
    Basic,
    Fast,
    Tank
};

class Mob : public Character {
    float _targetX = 0.0f;
    float _targetY = 0.0f;
    float _knockbackX = 0.0f;
    float _knockbackY = 0.0f;
    float _attackCooldown = 0.0f;
    float _attackCooldownMax = 1.0f;

public:
    Mob(float x, float y, const CharacterParams &p) : Character(x, y, p) {
    }

    ~Mob() override = default;

    void setTarget(float x, float y);

    virtual MobType getType() const { return MobType::Basic; }

    float getEffectiveSpeed() const;

    bool canAttack() const;

    void resetAttackCooldown();

    void applyKnockback(float dx, float dy);

    void update(float deltaTime) override;

private:
    std::pair<float, float> getMovementVector() const;

    void knockbackUpdate(float frictionFall);
};
