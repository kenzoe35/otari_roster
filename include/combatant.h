#ifndef COMBATANT_H
#define COMBATANT_H

#include <string>

class Combatant {
public:
    Combatant(const std::string& name, bool side, int max_hp, int armor_class, int attack_bonus, int damage, int initiative_modifier);
    virtual ~Combatant() = default;

    virtual void take_turn(Combatant* roster[], int count) = 0;
    virtual void describe() const = 0;

    bool is_alive() const;
    void take_damage(int amount);
    void roll_initiative();
    void attack(Combatant& target);

    std::string get_name() const;
    bool get_side() const;
    int get_initiative() const;
    int get_current_hp() const;
    int get_armor_class() const;

protected:
    std::string name_;
    bool side_;
    int max_hp_;
    int current_hp_;
    int armor_class_;
    int attack_bonus_;
    int damage_;
    int initiative_modifier_;
    int initiative_;
};

#endif
