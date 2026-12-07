#pragma once

#include "Entity.h"
#include "../interfaces/IDamageable.h"

class Character : public Entity, public IDamageable {
    float _speed;
    int _hp;
    int _maxHp;
    float _attackRangeSquared;
    int _damage;

public:
    Character(float x, float y, float width, float height, float speed, int hp, float attackRange,
              int damage) : Entity(x, y, width, height), _speed(speed), _hp(hp), _maxHp(hp),
                            _attackRangeSquared(attackRange * attackRange),
                            _damage(damage) {
    }

    ~Character() override = default;

    void takeDamage(int amount) override;

    int getHp() const override;

    int getMaxHp() const override;

    bool isAlive() const override;

    float getSpeed() const;

    float getAttackRangeSquared() const;

    int getDamage() const;
};
