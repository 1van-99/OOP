#include "Projectile.h"

void Projectile::update(float deltaTime) {
    moveBy(_velocityX * deltaTime, _velocityY * deltaTime);
    _lifetime -= deltaTime;
}

bool Projectile::isAlive() const {
    return _alive && _lifetime > 0.0f;
}

int Projectile::getDamage() const {
    return _damage;
}

void Projectile::destroy() {
    _alive = false;
}
