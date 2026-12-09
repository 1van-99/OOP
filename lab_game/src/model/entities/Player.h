#pragma once

#include "Character.h"

class Player : public Character {
    float _moveX = 0.0f;
    float _moveY = 0.0f;
    float _facingX = 1.0f;
    float _facingY = 0.0f;
    float _meleeCooldown = 0.0f;
    float _meleeCooldownMax = 0.5f;
    float _shootCooldown = 0.0f;
    float _shootCooldownMax = 0.7f;

public:
    Player(float x, float y, float width, float height, float speed, int hp, float attackRange,
           int damage) : Character(x, y, width, height, speed, hp, attackRange, damage) {
    }

    ~Player() override = default;

    void setMovementVector(float dx, float dy);

    float getFacingX() const;

    float getFacingY() const;

    bool canMeleeAttack() const;

    void resetMeleeCooldown();

    bool canShoot() const;

    void resetShootCooldown();

    void respawn(float spawnX, float spawnY);

    void update(float deltaTime) override;
};
