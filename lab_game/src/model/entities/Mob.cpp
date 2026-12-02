#include "Mob.h"

void Mob::update(float deltaTime) {
    moveBy(-getSpeed() * deltaTime, 0.0f);
}
