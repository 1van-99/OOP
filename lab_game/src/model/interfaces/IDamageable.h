#pragma once

class IDamageable {
public:
    virtual void takeDamage(int amount) = 0;
    virtual int getHp() const = 0;
    virtual int getMaxHp() const = 0;
    virtual ~IDamageable() = default;
};
