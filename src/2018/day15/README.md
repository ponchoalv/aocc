# Advent of Code 2018 — Day 15 (Beverage Bandits)

This folder contains a single-file C implementation that simulates the full Elf vs Goblin battle required for Day 15. The code is intentionally C89-compatible and builds on top of the project-wide `arena.h` allocator and `pch_ds.h` dynamic array helpers.

## High-Level Flow

1. **Parse input** (`parse_input`):
	- Reads the rectangular cave grid line by line.
	- Records base tiles (`.` or `#`) plus a list of `UnitTemplate` entries describing every Elf or Goblin starting position.

2. **Run simulation** (`run_simulation`):
	- Clones the immutable tile map into a scratch arena together with an `occupancy` array that stores which unit currently owns each tile.
	- Instantiates live `Unit` structs from the templates, assigning HP (200), attack power (configurable for Elves in Part 2), and IDs.
	- Loops through combat rounds until either faction is gone or an “Elf died” early-exit condition is triggered for Part 2.

3. **Per-round turn order**:
	- Collect indices of all living units, sort them by reading order (top-to-bottom, then left-to-right) using `order_compar`, and iterate through that list.
	- Skip any unit that died earlier in the round; this naturally handles casualties that happen before their turn.

4. **Per-unit turn**:
	- Determine the enemy faction (`enemy_kind`). If no enemies remain, the round stops and combat ends.
	- Try to **attack immediately** by calling `select_attack_target`, which inspects the four adjacent squares in reading-order priority, picking the enemy with the lowest HP (and then reading-order tie-breakers).
	- If no one is in range, **move one step**:
	  - Call `bfs_next_step` to locate the closest open square that is adjacent to any enemy.
	  - `bfs_next_step` performs a BFS flood fill across open tiles using a queue and two arrays: `dist` stores the distance from the unit’s current position, and `first_dir` remembers which initial direction (up/left/right/down) was used to reach each tile.
	  - Candidates (enemy-adjacent open tiles) are compared by distance, then by reading-order of the destination, then finally by the stored `first_dir`. The chosen `first_dir` tells the unit which single step to take.
	- After moving (if movement happened), try attacking again.
	- When an enemy’s HP drops to zero or below, mark it dead, clear the occupancy slot, and adjust the alive counters; for Part 2, optionally abort if any Elf dies.

5. **Trace support**:
	- Setting `DAY15_TRACE=1` opens `day15_trace.txt` and logs the grid and hit points after every round.
	- `DAY15_TRACE_LIMIT` can cap the number of snapshots.
	- `DAY15_DEBUG_MOVES` prints diagnostics to stderr when a BFS target cannot be found.

6. **Final score**:
	- When combat finishes, multiply the number of **completed** rounds by the sum of remaining HP to match the puzzle definition.

## Part 1 vs Part 2

| Part | Attack Power | Stopping Condition | Result |
|------|---------------|--------------------|--------|
| 1 | All units use attack power 3. | Fight to completion. | Return rounds × remaining HP. |
| 2 | Goblins stay at 3; try increasing Elf attack power starting at 4. | Stop the search once a full fight finishes with **zero** Elf deaths. | Return the first winning outcome’s score. |

Part 2 repeatedly calls `run_simulation` with `stop_on_elf_death=1`. As soon as an Elf dies, the simulation exits early and the outer loop increments the attack value.

## Key Data Structures

- `tiles`: immutable base grid (`.` or `#`).
- `occupancy`: parallel array storing the index of the unit occupying each open tile, or `-1` when empty.
- `units`: dynamic array of live state (position, HP, attack, faction, alive flag, ID).
- `order`: temporary array used to sort turns each round without physically reordering `units`.
- `dist`/`first_dir`: BFS working arrays allocated inside a per-call scratch arena to avoid heap churn.

## Building and Running

```sh
./nob solve 2018 15               # run against the default puzzle input
build/2018/day_15 path/to/file    # execute the compiled binary on a custom input
```

Set `DAY15_TRACE=1` to generate a `day15_trace.txt` snapshot log (helpful for debugging movement or verifying AoC examples).

## Troubleshooting Notes

- The BFS stores the **first step direction** for every reachable tile. This prevents the “equal distance but different path” stalemates that can otherwise freeze the battle.
- Because every allocation uses arenas and the code rewinds the arena between simulations, repeated Part 2 attempts stay efficient despite large BFS surfaces.
- If the build task (`./nob`) fails before reaching day 15 due to unrelated legacy files, run the `build/2018/day_15 …` command directly to focus on this puzzle.
