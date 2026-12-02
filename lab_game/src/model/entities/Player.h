#pragma once

#include "Character.h"

class Player : public Character {
    float _moveX = 0.0f;
    float _moveY = 0.0f;

public:
    Player(float x, float y, float width, float height, float speed, int hp, float attackRange,
           int damage) : Character(x, y, width, height, speed, hp, attackRange, damage) {
    }

    ~Player() override = default;

    void setMovementVector(float dx, float dy);

    void update(float deltaTime) override;
};
