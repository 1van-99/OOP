#pragma once

#include "HealthEntity.h"
#include "../interfaces/IDamageable.h"

class Character : public HealthEntity {
    float _speed;
    float _attackRangeSquared;
    int _damage;

public:
    Character(float x, float y, float width, float height, float speed, int hp, float attackRange,
              int damage) : HealthEntity(x, y, width, height, hp), _speed(speed),
                            _attackRangeSquared(attackRange * attackRange),
                            _damage(damage) {
    }

    ~Character() override = default;

    float getSpeed() const;

    float getAttackRangeSquared() const;

    int getDamage() const;
};
