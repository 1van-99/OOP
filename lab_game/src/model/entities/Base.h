#pragma once

#include "Entity.h"
#include "../interfaces/IDamageable.h"

class Base : public Entity, public IDamageable {
    int _hp;
    int _maxHp;

public:
    Base(float x, float y, float width, float height, int hp) : Entity(x, y, width, height), _hp(hp), _maxHp(hp) {
    }

    ~Base() override = default;

    void update(float deltaTime) override {
    }

    bool isAlive() const override;

    void takeDamage(int amount) override;

    int getHp() const override;

    int getMaxHp() const override;
};
