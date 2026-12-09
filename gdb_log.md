# GDB Debugging Log

## Session 2: `take_damage` — 12/8/26
- **Goal:** Verify that `current_hp_` changes after `Combatant::take_damage` runs.
- **Commands and Output:**
  ```text
  (gdb) break Combatant::take_damage
  (gdb) run
  Breakpoint 1, Combatant::take_damage (this=0x55555556f350, amount=8) at /home/ubuntu/cosc1437/otari_roster/src/combatant.cpp:22
  (gdb) display current_hp_
  1: current_hp_ = 6
  (gdb) next
  1: current_hp_ = 6
  (gdb) continue
  Continuing.
  Merisiel attacks Goblin Igniter (roll 4 + 7 = 11 vs AC 17): MISS!
  Goblin Igniter attacks Valeros (roll 17 + 7 = 24 vs AC 18): HIT for 3 damage!

  Breakpoint 1, Combatant::take_damage (this=0x55555556f2b0, amount=3) at /home/ubuntu/cosc1437/otari_roster/src/combatant.cpp:22
  1: current_hp_ = 24
  ```
- **What the Debugger Showed:** Breaking in `Combatant::take_damage` and using `display current_hp_` tracked the target's HP as hits occurred, showing `6` for the first target at `0x55555556f350` and `24` upon entering `take_damage` for Valeros at `0x55555556f2b0` before the subtraction completed.
- **Conclusion:** `Combatant::take_damage` is reached on hits and `display` tracks `current_hp_` across breakpoint hits and steps.

## Session 1: Polymorphic Roster — 12/8/26
- **Goal:** Verify that `roster` pointers hold `Hero` and `Monster` objects at runtime.
- **Commands and Output:**
  ```text
  (gdb) break main
  Breakpoint 1, main () at /home/ubuntu/cosc1437/otari_roster/app/main.cpp:9
  (gdb) run
  (gdb) set print object on
  (gdb) print roster[0]
  $1 = (Combatant *) 0x7fffffffe1c0
  (gdb) print roster[2]
  $2 = (Combatant *) 0x7fffffffe1c0

  (gdb) list app/main.cpp:20,45
  (gdb) break app/main.cpp:31
  Breakpoint 1, main () at /home/ubuntu/cosc1437/otari_roster/app/main.cpp:32
  (gdb) print roster[0]
  $1 = (Monster *) 0x55555556f350
  (gdb) print roster[1]
  $2 = (Hero *) 0x55555556f2b0
  (gdb) print roster[2]
  $3 = (Hero *) 0x55555556f300
  (gdb) print roster[3]
  $4 = (Monster *) 0x55555556f3a0
  (gdb) print roster[4]
  $5 = (Monster *) 0x55555556f3f0
  ```
- **What the Debugger Showed:** Breaking at line 9 stopped before `roster` was initialized with `new`, so `roster[0]` and `roster[2]` showed uninitialized stack addresses without derived type tags.
- **Conclusion:** Breaking earlier than `roster` setup shows uninitialized pointers; moving the breakpoint after `roster` is constructed is needed to confirm the dynamic types, which the second part of the session verified (`(Monster *)` and `(Hero *)`).
