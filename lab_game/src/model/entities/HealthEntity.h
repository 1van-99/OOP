#pragma once

#include "Entity.h"
#include "../interfaces/IDamageable.h"

class HealthEntity : public Entity, public IDamageable {
    int _hp;
    int _maxHp;

public:
    HealthEntity(float x, float y, float width, float height, int hp) : Entity(x, y, width, height), _hp(hp),
                                                                        _maxHp(hp) {
    }

    ~HealthEntity() override = default;

    void takeDamage(int amount) override;

    int getHp() const override;

    int getMaxHp() const override;

    bool isAlive() const override;

    void restoreFullHp();

    bool isFullHp() const;

    float getHpRatio() const;
};
