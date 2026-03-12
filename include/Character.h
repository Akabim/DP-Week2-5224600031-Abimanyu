#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>

class Character {
public:
    Character(const std::string& name, int hp, int attack);
    std::string GetName() const;
    int GetHP() const;
    int GetAttack() const;
    void TakeDamage(int damage);
    bool IsAlive() const;

private:
    std::string name_;
    int hp_;
    int attack_;
};

#endif
