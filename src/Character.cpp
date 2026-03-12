#include "Character.h"

Character::Character(const std::string& name, int hp, int attack)
    : name_(name), hp_(hp), attack_(attack) {}

std::string Character::GetName() const {
    return name_;
}

int Character::GetHP() const {
    return hp_;
}

int Character::GetAttack() const {
    return attack_;
}

void Character::TakeDamage(int damage) {
    hp_ -= damage;
    if (hp_ < 0) hp_ = 0;
}

bool Character::IsAlive() const {
    return hp_ > 0;
}
