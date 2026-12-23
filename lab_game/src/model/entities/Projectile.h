#pragma once

#include "Entity.h"

struct ProjectileParams {
    float width = 0.0f;
    float height = 0.0f;
    float velocityX = 0.0f;
    float velocityY = 0.0f;
    int damage = 0;
    float lifetime = 0.0f;
};

class Projectile : public Entity {
    float _velocityX;
    float _velocityY;
    int _damage;
    float _lifetime;
    bool _alive = true;

public:
    Projectile(float x, float y, const ProjectileParams &p) : Entity(x, y, p.width, p.height), _velocityX(p.velocityX),
                                                              _velocityY(p.velocityY), _damage(p.damage),
                                                              _lifetime(p.lifetime) {
    }

    ~Projectile() override = default;

    void update(float deltaTime) override;

    bool isAlive() const override;

    int getDamage() const;

    void destroy();
};
