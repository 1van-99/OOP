#pragma once

#include "Entity.h"

class Turret : public Entity {
    float _attackRangeSquared;
    int _damage;
    float _cooldown = 0.0f;
    float _cooldownMax;

public:
    Turret(float x, float y, float width, float height,
           float attackRange, int damage, float cooldownMax) : Entity(x, y, width, height),
                                                               _attackRangeSquared(attackRange * attackRange),
                                                               _damage(damage), _cooldownMax(cooldownMax) {
    }

    ~Turret() override = default;

    void update(float deltaTime) override;

    bool canShoot() const;

    void resetShootCooldown();

    float getAttackRangeSquared() const;

    int getDamage() const;
};
