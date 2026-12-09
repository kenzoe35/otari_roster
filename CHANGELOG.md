# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).


## [Unreleased]

## [0.0.2] - 2026-12-08

### Added
- `describe' overrides for Hero and Monster

### Changed
- Updated 'describe' flowcharts for both Hero and Monster to match current code

### Fixed
- N/A

## [0.0.1] - 2026-12-08

### Added
- `is_alive', 'take_damage', 'roll_initiative', 'attack', and getters for Combatant Class
- 'take_turn' override for Hero

### Changed
- Updated 'take_turn' flowchart to match current code

### Fixed
- N/A

## Example Format [Unreleased]

### Added
- Planned or in-progress features not yet in a tagged release.

## [0.0.1] - 2026-12-07 Example

### Added
- `combat_over`, `sort_by_initiative` (descending insertion sort), and `find_by_name` functions.
- Interactive `main()` menu loop supporting roster display, single combat rounds, name lookups, and clean exit.

### Changed
- Finalized `main()` setup to build the roster, roll initiative, and sort once before entering the menu loop.
- Updated Option 2 ("Run one combat round") to return to the menu after checking `combat_over` rather than re-entering the round loop.

### Fixed
- Swapped `find_by_name` lookup branch labels in `main` menu so `>= 0` displays the combatant and `-1` prints a not-found message.
