#pragma once

#include "Entity.h"
#include "HealthEntity.h"
#include "../interfaces/IDamageable.h"

class Base : public HealthEntity {
public:
    Base(float x, float y, float width, float height, int hp) : HealthEntity(x, y, width, height, hp) {
    }

    ~Base() override = default;

    void update(float deltaTime) override {
    }
};
