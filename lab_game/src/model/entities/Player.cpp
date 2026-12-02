#include "Player.h"
#include <math.h>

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

void Player::update(float deltaTime) {
    moveBy(_moveX * getSpeed() * deltaTime, _moveY * getSpeed() * deltaTime);
}
