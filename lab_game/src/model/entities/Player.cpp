#include "Player.h"
#include <cmath>

void Player::setMovementVector(float dx, float dy) {
    float len = std::sqrt(dx * dx + dy * dy);
    if (len > 0.0f) {
        _moveX = dx / len;
        _moveY = dy / len;
    } else {
        _moveX = 0.0f;
        _moveY = 0.0f;
    }
}

float Player::getFacingX() const {
    return _facingX;
}

float Player::getFacingY() const {
    return _facingY;
}

bool Player::canMeleeAttack() const {
    return _meleeCooldown <= 0.0f;
}

void Player::resetMeleeCooldown() {
    _meleeCooldown = _meleeCooldownMax;
}

bool Player::canShoot() const {
    return _shootCooldown <= 0.0f;
}

void Player::resetShootCooldown() {
    _shootCooldown = _shootCooldownMax;
}

void Player::respawn(float spawnX, float spawnY) {
    restoreFullHp();
    setPosition(spawnX, spawnY);
    _moveX = 0.0f;
    _moveY = 0.0f;
    _facingX = 1.0f;
    _facingY = 0.0f;
    _meleeCooldown = 0.0f;
    _shootCooldown = 0.0f;
}

void Player::update(float deltaTime) {
    if (!isAlive()) return;
    if (_moveX != 0.0f || _moveY != 0.0f) {
        _facingX = _moveX;
        _facingY = _moveY;
    }

    moveBy(_moveX * getSpeed() * deltaTime, _moveY * getSpeed() * deltaTime);

    _meleeCooldown -= deltaTime;
    if (_meleeCooldown < 0.0f) {
        _meleeCooldown = 0.0f;
    }

    _shootCooldown -=deltaTime;
    if (_shootCooldown < 0.0f) {
        _shootCooldown = 0.0f;
    }
}
