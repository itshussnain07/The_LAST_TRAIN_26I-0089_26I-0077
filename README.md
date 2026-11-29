# The Last Train
### Programming Fundamentals Project — Procedural C++

CS-1002: Programming Fundamentals (AI & DS)
**Course:** CS-1002 — Programming Fundamentals  
**Program:** Artificial Intelligence & Data Science  
**University:** FAST-NUCES

---

## 1. Project Overview

The Last Train is a text-based, floor-exploration and survival game developed in C++ using procedural programming concepts.

The player explores a five-floor building, collects important items, solves clues, manages limited resources, rescues a passenger and a cat, and prepares the train to complete the mission.

The project focuses on applying fundamental programming concepts, including functions, loops, conditional statements, file handling, arrays, strings, and modular programming.

## 2. Architecture Overview

This project strictly follows primitive procedural programming concepts.

- **No Structures / No OOP:** All variables, game statuses, inventory, and building rooms are stored using primitive data types (`int`, `char`, `bool`) and multidimensional parallel arrays.
- **Modular Design:** The program is divided into multiple header and implementation files.
- **File Handling:** Building layouts and initial game states are loaded from external text files.
- **Parallel Arrays:** Room connections, entities, and entity counts are stored separately.

### Project Directory Structure

```text
The-Last-Train/
│
├── include/
│   ├── config.h
│   ├── state.h
│   ├── level.h
│   ├── simulator.h
│   ├── physics.h
│   ├── switches.h
│   ├── logger.h
│   ├── util.h
│   └── viewer_iface.h
│
├── src/
│   └── core/
│       ├── main.cpp
│       ├── level.cpp
│       ├── simulator.cpp
│       ├── physics.cpp
│       ├── switches.cpp
│       ├── logger.cpp
│       ├── util.cpp
│       └── viewer_iface_core.cpp
│
├── data/
│   ├── building.txt
│   └── initial-state.txt
│
├── out/
│   ├── savegame.txt
│   └── game_summary.txt
│
├── docs/
│   └── Project_Diagram.jpg
│
└── README.md
```

## 3. Building Layout

The building contains:

- 5 floors
- 4 rooms per floor
- 20 rooms in total

The player can travel between connected rooms using different types of connections.

### Connection Symbols

| Symbol | Description |
|:---:|---|
| `D` | Ordinary door |
| `W` | Window |
| `L` | Locked door |
| `#` | Solid wall |
| ` ` | No horizontal connection |
| `S` | Stairs |
| `1` | Lift connection marker |
| `2` | Second lift connection marker |

Some connections require specific items or conditions before the player can use them.

## 4. Game Objectives

The main objective is to prepare the train and complete the rescue mission.

The player must:

1. Explore the building and collect useful items.
2. Find the Master Key to access locked areas.
3. Discover the three clue digits.
4. Use the correct code to unlock the cabinet.
5. Obtain the Train Key.
6. Find the Fuse and restore the second lift.
7. Obtain the Lift Pass when required.
8. Rescue the passenger.
9. Secure the cat using the Cat Carrier.
10. Prepare and board the train to complete the mission.

## 5. Game Resources

The player must manage three main resources:

| Resource | Initial Value | Purpose |
|---|---:|---|
| Energy | 100 | Used for movement and actions |
| Time | 50 | Limited time available to complete the mission |
| Score | 0 | Tracks the player's progress |

Different actions consume different amounts of energy and time. Certain items can restore resources or provide additional time.

The player must manage these resources carefully to complete the objectives.

## 6. Inventory and Collectible Items

The game contains several collectible items.

| Symbol | Item |
|:---:|---|
| `<` | Master Key |
| `)` | Energy Pack |
| `\` | Emergency Toolkit |
| `4` | Clue Digit 4 |
| `2` | Clue Digit 2 |
| `7` | Clue Digit 7 |
| `*` | Fuse |
| `~` | Cat |
| `;` | Control Panel |
| `(` | Lift Pass |
| `!` | Passenger |
| `%` | Medical Kit |
| `$` | Emergency Card |
| `^` | Cabinet Train Key |
| `@` | Cat Carrier |
| `&` | Observation Token |

The inventory has a maximum capacity of 10 items.

## 7. Source File Responsibilities

| File | Responsibility |
|---|---|
| `main.cpp` | Initializes game variables, loads files, and starts the simulation |
| `level.cpp` | Loads the building map and initial game state; validates starting locations |
| `simulator.cpp` | Controls the main game flow, player commands, and mission progression |
| `physics.cpp` | Handles movement, connections, inventory operations, and resource changes |
| `switches.cpp` | Handles interactive game mechanisms and related conditions |
| `logger.cpp` | Handles game logging and saving or reporting information |
| `util.cpp` | Provides reusable utility functions |
| `viewer_iface_core.cpp` | Provides the core interface between the simulation and viewer |

### Header Files

Header files contain function declarations, constants, and shared definitions used across the project.

- `config.h` — Game configuration and limits.
- `state.h` — Shared game-state constants and entity definitions.
- `level.h` — Building and initial-state loading functions.
- `simulator.h` — Simulation and command-handling declarations.
- `physics.h` — Movement and resource-management declarations.
- `switches.h` — Interactive mechanism declarations.
- `logger.h` — Logging and reporting declarations.
- `util.h` — Utility function declarations.
- `viewer_iface.h` — Viewer interface declarations.

## 8. Programming Concepts Used

The project demonstrates the practical application of the following C++ concepts:

- Primitive data types
- Variables and constants
- One-dimensional and multidimensional arrays
- Parallel arrays
- Functions and function parameters
- Pass by value and pass by reference
- Conditional statements (`if`, `else`, `switch`)
- Loops (`for`, `while`)
- Nested loops
- Character and string handling
- File input and output
- Header files and modular programming
- Input validation
- Boolean flags and game-state management

## 9. Build Instructions

### Requirements

- C++ compiler supporting C++17
- GCC / G++
- C++ standard library

### Compile the Project

Open a terminal in the project's root directory and execute:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```

### Run the Project

**Linux / macOS:**

```bash
./last_train
```

**Windows:**

```bash
.\last_train.exe
```

Run the executable from the project's root directory so that the relative paths to the `data/` files resolve correctly.

## 10. Data Files

The project uses external text files to initialize the game.

- `data/building.txt` — Contains the building layout, room connections, and entity placements.
- `data/initial-state.txt` — Contains the initial mission status and objective settings.

The program reads these files during initialization.

## 11. Output Files

The `out/` directory is reserved for generated game information.

- `savegame.txt` — Used for storing game-state information.
- `game_summary.txt` — Used for recording the game session summary.

## 12. Project Constraints

The implementation follows the Programming Fundamentals project requirements:

- No structures (`struct`).
- No classes or object-oriented programming.
- No custom object-based data models.
- Primitive data types and parallel arrays are used for data storage.
- Functions are used to divide the program into manageable modules.
- The project is implemented in C++ using the C++17 standard.

---

**Project:** The Last Train  
**Course:** CS-1002 — Programming Fundamentals  
**Language:** C++  
**Programming Approach:** Procedural Programming