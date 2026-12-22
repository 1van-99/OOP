#pragma once

#include "Mob.h"

class TankMob : public Mob {
public:
    TankMob(float x, float y, const CharacterParams &p)
        : Mob(x, y, p) {
    }

    ~TankMob() override = default;

    MobType getType() const override { return MobType::Tank; }
};
