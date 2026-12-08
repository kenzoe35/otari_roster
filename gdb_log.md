# GDB Debugging Log

## Session 1 — YYYY-MM-DD
- **Target / Build:** `menace_sim` (built with `-g -O0`)
- **Goal / Symptom:** Describe what function, test case, or bug you are investigating (e.g., wrong initiative sort order, segfault in `take_turn`, HP dropping below 0).

### Commands & Observations
```gdb
b main.cpp:XX
run
info locals
print roster[0]->get_initiative()
continue
