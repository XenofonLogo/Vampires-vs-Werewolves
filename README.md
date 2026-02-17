
# OOP Console Game

This is a small, turn-based console strategy game implemented in modern C++ (C++17).

## Description

- You control a single Avatar who joins either the Vampires or the Werewolves team.
- The map is a square grid (diameter chosen at game start). Each cell is represented internally by an integer value and stored in a `std::vector<int>`.
- Two AI teams (Vampires and Werewolves) are spawned on the map with counts determined by map size.

## How it works

- On launch the player provides a username, selects a team (Vampires or Werewolves), and chooses a map diameter between 10 and 40.
- The map is randomly generated and entities (player, vampires, werewolves) are placed on free cells.
- Each round the player inputs an action (`W`, `A`, `S`, `D` to move, `M` to use a magic potion, `P` to pause, `0` to quit).
- After the player's move, AI-controlled Vampires and Werewolves take turns moving or attacking according to simple rules.
- Entities have health, attack, defense and may carry health or magic potions. Combat reduces health based on attack/defense comparisons.

## Goal

- Eliminate the opposing team's entities while keeping your team alive. If both teams are eliminated simultaneously the result is a draw.

## Code structure

- `main.cpp`: game entry, input loop, and high-level orchestration.
- `include/` and `src/`: modular headers and implementations (map logic, entities, portable IO helpers).
- `Makefile`: build rules for GNU g++ (C++17).

## Build & Run

Compile and run with:

```bash
make
./main
```

