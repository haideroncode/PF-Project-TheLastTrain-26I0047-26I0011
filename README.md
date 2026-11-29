# The Last Train - Programming Fundamentals Project 

CS-1002: Programming Fundamentals

A deterministic text-based rescue game. The player moves through a 5-floor, 20-room
building, rescues the injured passenger and the cat, finds the clue digits 4-2-7,
unlocks the cabinet for the Train Key and boards the train before Energy or Time runs out.

## Architecture Overview
This project strictly follows primitive procedural programming concepts:
- **No Structs / No OOP**: all game state is stored in primitive types (`int`, `char`, `bool`) and multi-dimensional parallel arrays.
- `include/`: header files (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`).
- `src/core/`: implementation files.
- `data/`: building map (`building.txt`), start configuration (`initial-state.txt`) and test input files.
- `out/`: saved game (`savegame.txt`) and final report (`game_summary.txt`). A completed sample run is committed.
- `docs/`: `projecdiagram.jpg`, `flowchart.png`, `consoleui.png`.

## Build
Run all commands from the project root folder (the one that contains `data/` and `out/`),
because the program uses relative paths (`./data/...`, `./out/...`).

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```

## Run (interactive)
```bash
./last_train
```
Windows PowerShell: `.\last_train.exe`

1. Enter a starting room as `floor room`, e.g. `4 2`.
2. Type `help` to see all commands.

| Command | Meaning |
|---|---|
| `move F R` | move to a connected room, e.g. `move 4 1` |
| `inspect` | search the room (reveals clue digits) |
| `collect S` | pick up item with symbol S, e.g. `collect <` |
| `use S` | use an item, e.g. `use %` |
| `code 427` | try a code on the cabinet in F5-R1 |
| `look` / `map` / `goals` | room items / building map / objective checklist |
| `save` / `load` | write or read `out/savegame.txt` |
| `quit` | leave the game |

## Run the test files
Linux / macOS / Git Bash:
```bash
./last_train < data/test_full.txt
```
Windows PowerShell (`<` does not work in PowerShell):
```bash
cmd /c "last_train.exe < data\test_full.txt"
```

| File | What it shows | Expected result |
|---|---|---|
| `data/test_full.txt` | every objective, including fuse and lift pass | VICTORY, score 520, Energy 7, Time 2 |
| `data/test_win.txt` | victory using the emergency card only | VICTORY, score 480, Energy 14, Time 7 |
| `data/test_fail.txt` | moving back and forth until energy runs out | FAILURE, score 0 |
| `data/test_invalid.txt` | bad start rooms, bad commands, locked cabinet | every bad input rejected, no crash |
| `data/test_save.txt` | plays a few moves and saves | writes `out/savegame.txt` |

## Verify determinism
Run the same input twice and compare the outputs. They must be identical.

Linux / macOS / Git Bash:
```bash
./last_train < data/test_full.txt > run1.txt && cp out/game_summary.txt summary1.txt
./last_train < data/test_full.txt > run2.txt && cp out/game_summary.txt summary2.txt
cmp run1.txt run2.txt && cmp summary1.txt summary2.txt && echo IDENTICAL
```
Windows PowerShell:
```bash
cmd /c "last_train.exe < data\test_full.txt > run1.txt"; copy out\game_summary.txt summary1.txt
cmd /c "last_train.exe < data\test_full.txt > run2.txt"; copy out\game_summary.txt summary2.txt
fc run1.txt run2.txt; fc summary1.txt summary2.txt
```
`fc` prints `FC: no differences encountered` when the files match.

The game uses no random numbers and no clock, so the same start room and the same
commands always give the same energy, time, score and summary file.

## Output files
- `out/game_summary.txt`: written only when the game ends in victory or defeat. It holds the final score,
  remaining energy and time, the objective checklist and a **session audit** (every command with the
  room, energy, time and score after it).
- `out/savegame.txt`: written by `save`. Line order: floor, room, energy, time, score, inventory count,
  inventory symbols, 16 objective flags (0/1), emergency trips left, entity counts per room (5 lines of 4),
  then the entity symbols of each room (20 lines).
