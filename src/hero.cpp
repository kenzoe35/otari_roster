#include "Hero.h"
#include <iostream>

Hero::Hero(const std::string& name, int max_hp, int armor_class,
           int attack_bonus, int damage, int initiative_modifier)
    : Combatant(name, true, max_hp, armor_class, attack_bonus, damage, initiative_modifier) {}

void Hero::take_turn(Combatant* roster[], int count) {
    if (!is_alive()) {
        return;
    }

    Combatant* target = nullptr;
    int lowest_hp = 0;

    for (int i = 0; i < count; ++i) {
        if (roster[i] != nullptr && roster[i]->is_alive() && !roster[i]->get_side()) {
            int hp = roster[i]->get_current_hp();
            if (target == nullptr || hp < lowest_hp) {
                lowest_hp = hp;
                target = roster[i];
            }
        }
    }

    if (target != nullptr) {
        attack(*target);
    }
}

void Hero::describe() const {
    std::cout << name_ << " | Hero | HP: " << current_hp_ << " | AC: " << armor_class_ << "\n";
}
