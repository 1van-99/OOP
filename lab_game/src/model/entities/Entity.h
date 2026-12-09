#pragma once

#include "../interfaces/IUpdatable.h"

class Entity : public IUpdatable {
    // Координаты левого верхнего угла прямоугольника
    float _x;
    float _y;
    float _width;
    float _height;

public:
    Entity(float x, float y, float width, float height) : _x(x), _y(y), _width(width), _height(height) {
    }

    virtual ~Entity() = default;

    virtual bool isAlive() const { return true; }

    float getX() const;

    float getY() const;

    float getWidth() const;

    float getHeight() const;

    void setPosition(float newX, float newY);

    void moveBy(float dx, float dy);
};
