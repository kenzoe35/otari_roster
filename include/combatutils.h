#ifndef COMBAT_UTILS_H
#define COMBAT_UTILS_H

#include <string>

class Combatant;

void run_round(Combatant* roster[], int count);
bool combat_over(Combatant* roster[], int count);
void sort_by_initiative(Combatant* roster[], int count);
int find_by_name(Combatant* roster[], int count, const std::string& target_name);

#endif
