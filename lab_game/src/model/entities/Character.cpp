#include "Character.h"

float Character::getSpeed() const {
    return _speed;
}

float Character::getAttackRangeSquared() const {
    return _attackRangeSquared;
}

int Character::getDamage() const {
    return _damage;
}
