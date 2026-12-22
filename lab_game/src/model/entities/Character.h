#pragma once

#include "HealthEntity.h"

struct CharacterParams {
    float width = 0.0f;
    float height = 0.0f;
    float speed = 0.0f;
    int hp = 0;
    float attackRange = 0.0f;
    int damage = 0;
};

class Character : public HealthEntity {
    float _speed;
    float _attackRangeSquared;
    int _damage;

public:
    Character(float x, float y, const CharacterParams &p) : HealthEntity(x, y, p.width, p.height, p.hp),
                                                            _speed(p.speed),
                                                            _attackRangeSquared(p.attackRange * p.attackRange),
                                                            _damage(p.damage) {
    }

    ~Character() override = default;

    float getSpeed() const;

    float getAttackRangeSquared() const;

    int getDamage() const;
};
