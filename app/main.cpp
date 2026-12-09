#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include "Hero.h"
#include "Monster.h"
#include "CombatUtils.h"

int main() {
    std::srand(1437);

    // TODO: build Combatant* roster[count]
    const int count = 5;
    Combatant* roster[count] = {
        new Hero("Valeros", 24, 18, 9, 8, 5),
        new Hero("Merisiel", 15, 18, 7, 7, 7),
        new Monster("Goblin Warrior", 6, 16, 7, 3, 2),
        new Monster("Goblin Igniter", 15, 17, 7, 3, 4),
        new Monster("Orc Scrapper", 18, 14, 7, 7, 5)
    };

    // TODO: roll_initiative() for all, then sort_by_initiative()
    for (int i = 0; i < count; ++i) {
        roster[i]->roll_initiative();
    }
    sort_by_initiative(roster, count);

    // TODO: run 4-option menu loop
    int round = 1;
    int choice = 0;

    while (choice != 4) {
        std::cout << "\n=== Menace Under Otari Combat Menu ===\n"
            << "1. Print Roster\n"
            << "2. Run One Combat Round\n"
            << "3. Find Combatant by Name\n"
            << "4. Quit\n"
            << "Enter choice: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Please enter a number between 1 and 4.\n";
            choice = 0;
            continue;
        }
        
        if (choice == 1) {
            std::cout << "\n--- Current Roster (initiative Order) ---\n";
            for (int i = 0; i < count; ++i) {
                if (roster[i] != nullptr) {
                    std::cout << "[Init " << std::setw(2) << roster[i]->get_initiative() << "] ";
                    roster[i]->describe();
                }
            }
        }
        else if (choice == 2) {
            if (combat_over(roster, count)) {
                std::cout << "\nCombat is already over!\n";
            }
            else {
                std::cout << "\n--- Round " << round << " ---\n";
                run_round(roster, count);
                ++round;

                if (combat_over(roster, count)) {
                    std::cout << "\n=== Combat Over! ===\n";
                }
            }
        }
        else if (choice == 3) {
            std::cout << "Enter combatant name: ";
            std::string target_name;
            std::getline(std::cin >> std::ws, target_name);

            int index = find_by_name(roster, count, target_name);
            if (index != -1 && roster[index] != nullptr) {
                std::cout << "Found at index " << index << " (Init "
                    << roster[index]->get_initiative() << ") ";
                roster[index]->describe();
            }
            else {
                std::cout << "Combatant \"" << target_name << "\" not found. \n";
            }
        }
        else if (choice == 4) {
            std::cout << "\nExiting combat simulation...\n";
        }
        else {
            std::cout << "Please select a valid option (1-4).\n";
        }
    }


    // TODO: delete heap-allocated Combatant pointers
    for (int i = 0; i < count; ++i) {
        delete roster[i];
        roster[i] = nullptr;
    }

    return 0;
}
