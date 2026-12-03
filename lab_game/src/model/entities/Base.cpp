#include "Base.h"

bool Base::isAlive() const {
    return _hp > 0;
}

void Base::takeDamage(int amount) {
    _hp -= amount;
    if (_hp < 0) {
        _hp = 0;
    }
}

int Base::getHp() const {
    return _hp;
}

int Base::getMaxHp() const {
    return _maxHp;
}
