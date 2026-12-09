#pragma once

#include "Entity.h"

class Projectile : public Entity {
    float _velocityX;
    float _velocityY;
    int _damage;
    float _lifetime;
    bool _alive = true;

public:
    Projectile(float x, float y, float width, float height, float vx, float vy, int damage,
               float lifetime) : Entity(x, y, width, height), _velocityX(vx), _velocityY(vy), _damage(damage),
                                 _lifetime(lifetime) {
    }

    ~Projectile() override = default;

    void update(float deltaTime) override;

    bool isAlive() const override;

    int getDamage() const;

    void destroy();
};
