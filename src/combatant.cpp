#include "combatant.h"
#include <cstdlib>
#include <iostream>

Combatant::Combatant(const std::string& name, bool side, int max_hp, int armor_class,
                     int attack_bonus, int damage, int initiative_modifier)
    : name_(name),
      side_(side),
      max_hp_(max_hp),
      current_hp_(max_hp),
      armor_class_(armor_class),
      attack_bonus_(attack_bonus),
      damage_(damage),
      initiative_modifier_(initiative_modifier),
      initiative_(0) {}

bool Combatant::is_alive() const {
    return current_hp_ > 0;
}

void Combatant::take_damage(int amount) {
    if (amount > 0) {
        current_hp_ -= amount;
        if (current_hp_ < 0) {
            current_hp_ = 0;
        }
    }
}

void Combatant::roll_initiative() {
    int d20 = (std::rand() % 20) + 1;
    initiative_ = d20 + initiative_modifier_;
}

void Combatant::attack(Combatant& target) {
    int d20 = (std::rand() % 20) + 1;
    int total = d20 + attack_bonus_;

    std::cout << name_ << " attacks " << target.get_name()
              << " (roll " << d20 << " + " << attack_bonus_ << " = " << total
              << " vs AC " << target.get_armor_class() << "): ";

    if (total >= target.get_armor_class()) {
        std::cout << "HIT for " << damage_ << " damage! \n";
        target.take_damage(damage_);
    }
    else {
        std::cout << "MISS!\n";
    }
}

std::string Combatant::get_name() const {
    return name_;
}

bool Combatant::get_side() const {
    return side_;
}

int Combatant::get_initiative() const {
    return initiative_;
}

int Combatant::get_current_hp() const {
    return current_hp_;
}

int Combatant::get_armor_class() const {
    return armor_class_;
}
