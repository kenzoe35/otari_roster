#include "CombatUtils.h"
#include "Combatant.h"
#include <iostream>

void run_round(Combatant* roster[], int count) {
    for (int i = 0; i < count; ++i) {
        if (roster[i] != nullptr && roster[i]->is_alive() && !combat_over(roster, count)) {
            roster[i]->take_turn(roster, count);
        }
    }
}

bool combat_over(Combatant* roster[], int count) {
    bool any_hero_alive = false;
    bool any_monster_alive = false;

    for (int i = 0; i < count; ++i) {
        if (roster[i] != nullptr && roster[i]->is_alive()) {
            if (roster[i]->get_side()) {
                any_hero_alive = true;
            }
            else {
                any_monster_alive = true;
            }
        }
    }
    return !any_hero_alive || !any_monster_alive;
}

void sort_by_initiative(Combatant* roster[], int count) {
}

int find_by_name(Combatant* roster[], int count, const std::string& target_name) {
    return -1;
}
