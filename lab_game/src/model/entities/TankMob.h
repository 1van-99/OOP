#pragma once

#include "Mob.h"

class TankMob : public Mob {
public:
    TankMob(float x, float y)
        : Mob(x, y, 28.0f, 28.0f, 40.0f, 100, 0.0f, 20) {
    }

    ~TankMob() override = default;

    MobType getType() const override { return MobType::Tank; }
};
