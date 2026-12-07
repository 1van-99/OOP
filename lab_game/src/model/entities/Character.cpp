#include "Character.h"

void Character::takeDamage(int amount) {
    _hp -= amount;
    if (_hp < 0) {
        _hp = 0;
    }
}

int Character::getHp() const {
    return _hp;
}

int Character::getMaxHp() const {
    return _maxHp;
}

bool Character::isAlive() const {
    return _hp > 0;
}

float Character::getSpeed() const {
    return _speed;
}

float Character::getAttackRangeSquared() const {
    return _attackRangeSquared;
}

int Character::getDamage() const {
    return _damage;
}
