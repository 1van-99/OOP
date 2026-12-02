#pragma once

#include "Character.h"

class Mob : public Character {
public:
    Mob(float x, float y, float width, float height,
        float speed, int hp, float attackRange, int damage) : Character(x, y, width, height, speed, hp, attackRange,
                                                                        damage) {
    }

    ~Mob() override = default;

    void update(float deltaTime) override;
};
