#pragma once

#include "Mob.h"

class FastMob : public Mob {
public:
    FastMob(float x, float y, const CharacterParams &p)
        : Mob(x, y, p) {
    }

    ~FastMob() override = default;

    MobType getType() const override { return MobType::Fast; }
};
