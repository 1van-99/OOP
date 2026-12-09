#pragma once

#include "Mob.h"

class FastMob : public Mob {
public:
    FastMob(float x, float y)
        : Mob(x, y, 16.0f, 16.0f, 150.0f, 15, 0.0f, 5) {
    }

    ~FastMob() override = default;

    MobType getType() const override { return MobType::Fast; }
};
