#include "Entity.h"

float Entity::getX() const {
    return _x;
}

float Entity::getY() const {
    return _y;
}

float Entity::getWidth() const {
    return _width;
}

float Entity::getHeight() const {
    return _height;
}

void Entity::setPosition(float newX, float newY) {
    _x = newX;
    _y = newY;
}

void Entity::moveBy(float dx, float dy) {
    _x += dx;
    _y += dy;
}
