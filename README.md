# H.U.SLAND - RealmShaper Simulation

A C++ simulation of a fantasy game world developed for the BBM203 Software Laboratory I course. This project implements advanced tree-based data structures to manage game environments, player hierarchies, and dynamic interactions.

## Features

* **AVL Tree-Based Map (`Map` & `Isle`):**
  * Represents the game world as a self-balancing binary search tree (AVL Tree).
  * Manages islands (`Isle`) alphabetically by name, automatically handling tree rotations to maintain optimal access depths.
  * Implements dynamic item distribution mechanisms (Goldium, Einsteinium, Amazonite) using Breadth-First Search (BFS) and Depth-First Search (Pre-order, Post-order) traversals.
* **Complete Binary Tree for Players (`ShaperTree` & `RealmShaper`):**
  * Maintains a hierarchy of players (`RealmShaper`) using an array-based complete binary tree.
  * Implements a dueling system where players challenge their parent nodes; winners gain honour while losers lose honour, with dynamic position swapping based on the outcome.
* **Game World Execution (`GameWorld`):**
  * Parses real-time access and duel logs to simulate the game state.
  * Calculates tree-depth-based access restrictions, ensuring players can only explore islands commensurate with their rank in the `ShaperTree`.
  * Manages dynamic crafting of new islands and energy consumption.
* **File I/O Operations:**
  * Reads initial configurations (islands, players) and game events (access logs, duel logs) from text files.
  * Exports the final state of the AVL tree, the player hierarchy, and logs to specific output files.

## Architecture & Core Classes

* `Isle`: Represents a location in the game world, storing its name, item contents, and player capacity limits. Overloads relational operators for alphabetical sorting.
* `Map`: A custom AVL tree implementation handling the insertion, deletion, and balancing of `Isle` nodes.
* `RealmShaper`: Represents a player with attributes for energy levels, honour points, and current status.
* `ShaperTree`: An array-backed complete binary tree managing the player hierarchy and duel logic.
* `GameWorld`: The central controller that integrates the `Map` and `ShaperTree`, processes parsed event logs, and manages the simulation loop.

## Getting Started

### Prerequisites
* A C++11 compliant compiler (e.g., GCC, Clang).

### Compilation & Execution

1. Navigate to the root directory where your source files are located.
2. Compile the C++ files using the following command (assuming a `main.cpp` is used to drive the program):
   ```bash
   g++ -std=c++11 -g -o husland GameWorld.cpp Isle.cpp Map.cpp RealmShaper.cpp RealmShapers.cpp main.cpp