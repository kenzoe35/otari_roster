#include "Monster.h"
#include <iostream>

Monster::Monster(const std::string& name, int max_hp, int armor_class,
               int attack_bonus, int damage, int initiative_modifier)
    : Combatant(name, false, max_hp, armor_class, attack_bonus, damage, initiative_modifier) {}

void Monster::take_turn(Combatant* roster[], int count) {
}

void Monster::describe() const {
    std::cout << name_ << " | Monster | HP: " << current_hp_ << " | AC: " << armor_class_ << "\n";
}
