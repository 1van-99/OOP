#pragma once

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
    Mob(float x, float y, float width, float height,
        float speed, int hp, float attackRange, int damage) : Character(x, y, width, height, speed, hp, attackRange,
                                                                        damage) {
    }

    ~Mob() override = default;

    void setTarget(float x, float y);

    virtual MobType getType() const { return MobType::Basic; }

    float getEffectiveSpeed() const;

    bool canAttack() const;

    void resetAttackCooldown();

    void applyKnockback(float dx, float dy);

    void update(float deltaTime) override;
};
