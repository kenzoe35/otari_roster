# Analysis

## 1. Classes and Data

### 1.1 Damage-Average Conversion

Formula (from the project spec), using integer division:
`damage = (N * (M + 1)) / 2 + B`
- `N`: number of dice
- `M`: number of dice sides
- `B`: flat damage bonus

| Combatant | Strike Used | N | M | B | Calculation | Flat Damage | Ignored / Notes |
| :--- | :--- | :-: | :-: | :-: | :--- | :-: | :--- |
| Valeros | Longsword | 1 | 8 | 4 | `(1 * (8 + 1)) / 2 + 4 = 8` | 8 | Extra Strike effects/traits excluded per scope |
| Merisiel | Rapier | 1 | 6 | 4 | `(1 * (6 + 1)) / 2 + 4 = 7` | 7 | Extra Strike effects/traits excluded per scope |
| Goblin Warrior | Short Sword | 1 | 6 | 0 | `(1 * (6 + 1)) / 2 + 0 = 3` | 3 | Extra Strike effects/traits excluded per scope |
| Goblin Igniter | Torch | 1 | 4 | 1 | `(1 * (4 + 1)) / 2 + 1 = 3` | 3 | Extra fire/Strike effects excluded per scope |
| Orc Scrapper | Battle Axe | 1 | 8 | 3 | `(1 * (8 + 1)) / 2 + 3 = 7` | 7 | Extra Strike effects/traits excluded per scope |

### 1.2 Roster Stat Values

| Combatant | Side | Max HP | AC | Attack Bonus | Perception (Initiative Modifier) | Source Page |
| :--- | :--- | :-: | :-: | :-: | :-: | :--- |
| Valeros | Hero | 24 | 18 | 9 | 5 | Pre-Gen Fighter Sheet |
| Merisiel | Hero | 15 | 18 | 7 | 7 | Pre-Gen Rogue Sheet |
| Goblin Warrior | Monster | 6 | 16 | 7 | 2 | p. 67 |
| Goblin Igniter | Monster | 15 | 17 | 7 | 4 | p. 66 |
| Orc Scrapper | Monster | 18 | 14 | 7 | 5 | p. 73 |

### 1.3 Class: `Combatant` (Abstract Base)

| Data Member | Type | Access | Source / Initialization |
| :--- | :--- | :--- | :--- |
| `name` | `std::string` | `protected` | Stat block name |
| `side` | `bool` | `protected` | Set by derived class (`true` for Hero, `false` for Monster) |
| `max_hp` | `int` | `protected` | Stat block HP |
| `current_hp` | `int` | `protected` | Set at start equal to `max_hp` |
| `armor_class` | `int` | `protected` | Stat block AC |
| `attack_bonus` | `int` | `protected` | Primary Strike attack modifier |
| `damage` | `int` | `protected` | Flat average damage from Section 1.1 |
| `initiative_modifier` | `int` | `protected` | Stat block Perception modifier |
| `initiative` | `int` | `protected` | Rolled at runtime via `roll_initiative()` |

### 1.4 Class: `Hero` (Derives from `Combatant`)

- **New data members:** None
- **Behavior supplied:**
  - `take_turn`: Finds the living monster (`side == false` and `is_alive()`) with the lowest `current_hp` and calls `attack(target)`.
  - `describe`: Prints `name`, `"Hero"`, `current_hp`, and `armor_class`.

### 1.5 Class: `Monster` (Derives from `Combatant`)

- **New data members:** None
- **Behavior supplied:**
  - `take_turn`: Finds the first living hero (`side == true` and `is_alive()`) in roster order and calls `attack(target)`.
  - `describe`: Prints `name`, `"Monster"`, `current_hp`, and `armor_class`.

## 2. Function Interfaces

### 2.1 Member Functions: `Combatant`

| Function | Parameters | Returns | Kind | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| `Combatant` | `std::string name, bool side, int max_hp, int armor_class, int attack_bonus, int damage, int initiative_modifier` | Constructor | Non-virtual | Initializes combatant stats, sets `current_hp` to `max_hp`, and sets `initiative` to `0`. |
| `~Combatant` | None | Destructor | Virtual (`= default` / virtual) | Ensures derived destructors run cleanly when deleting through a `Combatant*`. |
| `take_turn` | `Combatant* roster[], int count` | `void` | Pure virtual (`= 0`) | Selects a valid target according to side rules and attacks it. |
| `describe` | None | `void` | Pure virtual (`= 0`) | Prints a summary line of the combatant's role, HP, and AC. |
| `is_alive` | None | `bool` | Non-virtual | Returns `true` if `current_hp` is greater than `0`. |
| `take_damage` | `int amount` | `void` | Non-virtual | Subtracts `amount` from `current_hp` without letting `current_hp` drop below `0`. |
| `roll_initiative` | None | `void` | Non-virtual | Rolls a d20 plus `initiative_modifier` and stores the result in `initiative`. |
| `attack` | `Combatant& target` | `void` | Non-virtual | Rolls a d20 plus `attack_bonus`, applies `damage` if total is greater than or equal to `target.armor_class`, and prints the result. |
| `get_name` | None | `std::string` | Non-virtual | Returns the combatant's `name`. |
| `get_side` | None | `bool` | Non-virtual | Returns the combatant's `side` (`true` for hero, `false` for monster). |
| `get_initiative` | None | `int` | Non-virtual | Returns the combatant's rolled `initiative`. |
| `get_current_hp` | None | `int` | Non-virtual | Returns the combatant's `current_hp`. |

### 2.2 Member Functions: `Hero` and `Monster`

| Class | Function | Parameters | Returns | Kind | Purpose |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `Hero` | `Hero` | `std::string name, int max_hp, int armor_class, int attack_bonus, int damage, int initiative_modifier` | Constructor | Non-virtual | Initializes a `Hero` combatant with `side = true`. |
| `Hero` | `take_turn` | `Combatant* roster[], int count` | `void` | Override | Attacks the living monster with the lowest `current_hp`. |
| `Hero` | `describe` | None | `void` | Override | Prints the hero's name, `"Hero"`, `current_hp`, and `armor_class`. |
| `Monster` | `Monster` | `std::string name, int max_hp, int armor_class, int attack_bonus, int damage, int initiative_modifier` | Constructor | Non-virtual | Initializes a `Monster` combatant with `side = false`. |
| `Monster` | `take_turn` | `Combatant* roster[], int count` | `void` | Override | Attacks the first living hero in roster order. |
| `Monster` | `describe` | None | `void` | Override | Prints the monster's name, `"Monster"`, `current_hp`, and `armor_class`. |

### 2.3 Free Functions

| Function | Parameters | Returns | Purpose |
| :--- | :--- | :--- | :--- |
| `sort_by_initiative` | `Combatant* roster[], int count` | `void` | Sorts `roster` in descending order of `initiative` while preserving original order on ties. |
| `find_by_name` | `Combatant* roster[], int count, const std::string& name` | `int` | Performs a linear search for `name` and returns its index, or `-1` if not found. |
| `run_round` | `Combatant* roster[], int count` | `void` | Iterates through `roster` in initiative order and calls `take_turn` for each living combatant. |
| `combat_over` | `Combatant* roster[], int count` | `bool` | Returns `true` if all heroes or all monsters have `0` HP. |
| `print_roster` | `Combatant* roster[], int count` | `void` | Calls `describe()` on every combatant in `roster`. |

## 3. Sort and Search Selection

### 3.1 Sorting Algorithm

- **Algorithm chosen:** Insertion Sort
- **Why it fits a roster of `n = 5` combatants:** For a small fixed roster (`n <= 10`, here `n = 5`), insertion sort has low overhead, is straightforward to write by hand without `<algorithm>`, and adapts well when elements are already close to sorted order.
- **Why it satisfies the stability requirement:** By shifting elements only when a subsequent combatant has a *strictly greater* initiative (`>`), combatants with equal initiative keep their relative roster order.
- **Comparisons for `n` combatants:** Worst case is `n * (n - 1) / 2` comparisons (for `n = 5`, that is `10` comparisons; best case when already sorted is `n - 1 = 4` comparisons).

### 3.2 Search Algorithm

- **Algorithm chosen:** Linear Search
- **Why linear search fits a roster ordered by initiative:** Binary search requires elements to be sorted by the search key (name), whereas `roster` is sorted by `initiative`. Maintaining a separate name-sorted index or sorting by name for `find_by_name` would add unnecessary complexity for at most 10 combatants.
- **Worst-case comparisons for `n` combatants:** `n` comparisons (for `n = 5`, at most `5` comparisons).
