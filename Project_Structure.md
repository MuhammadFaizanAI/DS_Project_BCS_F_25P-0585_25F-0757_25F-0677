
# MayDay-404 — Complete Project Blueprint

**Course:** CL1004 — Data Structures  
**Semester:** Fall 2026  
**Language:** C++17  
**Application:** Console-based Air Traffic Control Simulation  
**Repository:** `DS_Project_BCS_F_25P-0585_25F-0757_25F-0677`

---

# 1. Project Overview

MayDay-404 is a console-based Air Traffic Control (ATC) simulation game.

The player acts as a Controller/Radar Operator (CRO) and manages aircraft, crew, emergency landings, airspace, and security incidents.

The project demonstrates the practical implementation and integration of custom data structures and algorithms.

The main objectives are:

- Manage aircraft and crew records.
- Search flights efficiently.
- Manage normal and emergency landing requests.
- Maintain command history with undo and redo.
- Organize flights using BST and AVL trees.
- Represent airspace using a weighted graph.
- Perform BFS and DFS traversal.
- Find the fastest route using Dijkstra's algorithm.
- Calculate minimum radar coverage using MST.
- Simulate game events, ticks, and win/lose conditions.
- Load game data and save results using text files.

# 2. Project Organization

The project is divided into four phases containing eleven modules.

| Phase | Name | Modules |
|---|---|---|
| Phase 1 | Linear Structures | 1–3 |
| Phase 2 | Searchable Structures | 4–5 |
| Phase 3 | Graphs and Algorithms | 6–9 |
| Phase 4 | Integration | 10–11 |

## Phase 1 — Linear Structures

1. Aircraft and Crew Registry
2. Landing and Emergency Dispatch
3. Command History and Undo

## Phase 2 — Searchable Structures

4. Flight Manifest
5. Balanced Flight Index

## Phase 3 — Graphs and Algorithms

6. Airspace Network
7. Radar Sweep
8. Fastest Intercept Route
9. Minimum Radar Coverage

## Phase 4 — Integration

10. Game Loop and UI
11. File Persistence

---

# 3. Current Repository Structure

The following structure represents the organization of the implemented project. The proposed files in later sections are not automatically part of the current repository.

```text
DS_Project_BCS_F_25P-0585_25F-0757_25F-0677/
│
├── application/
│   │
│   ├── data/
│   │   ├── about.txt
│   │   ├── airspace.txt
│   │   ├── crew.txt
│   │   ├── flights.txt
│   │   ├── gamemenu.txt
│   │   ├── leaderboard.txt
│   │   ├── rules.txt
│   │   └── scenario.txt
│   │
│   ├── include/
│   │   ├── data_structures/
│   │   │
│   │   ├── models/
│   │   │   ├── flight.hpp
│   │   │   └── crew.hpp
│   │   │
│   │   ├── modules/
│   │   │   ├── registration.hpp
│   │   │   ├── emergency_landing.hpp
│   │   │   ├── command_history.hpp
│   │   │   ├── flight_manifest.hpp
│   │   │   ├── avl_flight.hpp
│   │   │   ├── space_graph.hpp
│   │   │   ├── radar_sweep.hpp
│   │   │   ├── route_finder.hpp
│   │   │   ├── radar_mst.hpp
│   │   │   └── leaderboard.hpp
│   │   │
│   │   └── game/
│   │       └── game_engine.hpp
│   │
│   └── src/
│       ├── modules/
│       │   ├── registration.cpp
│       │   ├── emergency_landing.cpp
│       │   ├── command_history.cpp
│       │   ├── flight_manifest.cpp
│       │   ├── avl_flight.cpp
│       │   ├── space_graph.cpp
│       │   ├── radar_sweep.cpp
│       │   ├── route_finder.cpp
│       │   ├── radar_mst.cpp
│       │   └── leaderboard.cpp
│       │
│       ├── game/
│       │   └── game_engine.cpp
│       │
│       └── main.cpp
│
├── report/
│
├── CMakeLists.txt
├── README.md
├── Project_Structure.md
└── LICENSE
```

**Note:** The `data_structures/` directory is intentionally shown without guessed filenames. Keep its entries synchronized with the actual repository.

---

# 4. Application Directory Responsibilities

## 4.1 `application/include/`

Contains header files declaring classes, structures, and functions.

| Directory | Responsibility |
|---|---|
| `models/` | Shared Flight and Crew records |
| `data_structures/` | Custom data structure implementations |
| `modules/` | Functional module declarations |
| `game/` | GameEngine declaration |

## 4.2 `application/src/`

Contains C++ implementation files.

| Directory/File | Responsibility |
|---|---|
| `modules/` | Implements the individual modules |
| `game/` | Implements game logic and coordination |
| `main.cpp` | Program entry point |

## 4.3 `application/data/`

Contains game input, configuration, and persistence files.

| File | Responsibility |
|---|---|
| `flights.txt` | Initial aircraft records |
| `crew.txt` | Crew member records |
| `airspace.txt` | Airspace sectors and corridors |
| `scenario.txt` | Scheduled game events |
| `rules.txt` | Game configuration and rules |
| `about.txt` | Game information |
| `gamemenu.txt` | Game menu content |
| `leaderboard.txt` | Saved game results |

---

# 5. Module Responsibilities

## Module 1 — Aircraft and Crew Registry

**Main class:** `Registration`

**Purpose:** Maintain active aircraft and crew records.

Required structures:

- Singly linked list.
- Hash table using linear probing.

Main operations:

- `addFlight()`
- `removeFlight()`
- `findFlight()`
- `displayAllFlights()`
- `addCrew()`
- `displayAllCrew()`

The Registration module owns the active Flight objects.

The linked list maintains flight records, while the hash table provides fast lookup by callsign.

## Module 2 — Landing and Emergency Dispatch

**Main class:** `EmergencyLanding`

**Purpose:** Manage normal and emergency aircraft arrivals.

Required structures:

- Custom FIFO Queue.
- Custom Min-Heap.

Main operations:

- `enqueueNormal()`
- `dequeueNormal()`
- `frontNormal()`
- `insertEmergency()`
- `extractMin()`
- `peekMin()`
- `processNextLanding()`
- `refreshEmergencyPriorities()`

Emergency flights are ordered by priority and then arrival tick.

Normal arrivals retain FIFO order.

## Module 3 — Command History and Undo

**Main class:** `CommandHistory`

**Purpose:** Record commands and support undo/redo operations.

Required structures:

- Doubly linked list for command history.
- Custom stack for undo.
- Custom stack for redo.

Main operations:

- `logCommand()`
- `pushSnapshot()`
- `undo()`
- `redo()`
- `displayHistory()`

Snapshots must preserve the previous state of affected flights.

## Module 4 — Flight Manifest

**Main class:** `BSTflight`

**Purpose:** Maintain an ordered flight index.

Required structure:

- Binary Search Tree.

Main operations:

- `insert()`
- `search()`
- `remove()`
- `inorderTraversal()`
- `height()`
- `destroyTree()`

The tree is ordered using flight callsigns.

## Module 5 — Balanced Flight Index

**Main class:** `AVLflight`

**Purpose:** Maintain a balanced flight index.

Required structure:

- AVL Tree.

Main operations:

- `insert()`
- `search()`
- `remove()`
- `inorderTraversal()`
- `height()`
- `destroyTree()`

Required balancing operations:

- Left rotation.
- Right rotation.
- Left-right rotation.
- Right-left rotation.

The AVL tree must remain balanced after insertion and deletion.

## Module 6 — Airspace Network

**Main class:** `SpaceGraph`

**Purpose:** Represent airspace sectors and corridors.

Required representations:

- Adjacency list.
- Adjacency matrix.

Main operations include:

- `addSector()`
- `addCorridor()`
- `removeCorridor()`
- `getWeight()`
- `displayAdjacencyList()`
- `displayAdjacencyMatrix()`

The graph is shared by RadarSweep, RouteFinder, and RadarMST.

## Module 7 — Radar Sweep

**Main class:** `RadarSweep`

**Purpose:** Search and traverse the airspace graph.

Required algorithms:

- Breadth-First Search (BFS).
- Depth-First Search (DFS).

Main operations:

- `bfsFrom()`
- `dfsFrom()`
- `isReachable()`
- `searchMissingFlight()`

BFS uses a custom queue. DFS uses a custom stack or recursion.

## Module 8 — Fastest Intercept Route

**Main class:** `RouteFinder`

**Purpose:** Find the fastest available route between airspace sectors.

Required algorithm:

- Dijkstra's shortest-path algorithm.

Main operations:

- `findFastestRoute()`
- `printRoute()`

The implementation must support route reconstruction using parent information.

The shortest-path calculation must use travel costs, not emergency priority values.

## Module 9 — Minimum Radar Coverage

**Main class:** `RadarMST`

**Purpose:** Calculate minimum-cost airspace connectivity.

Required algorithm:

- Prim's or Kruskal's Minimum Spanning Tree algorithm.

Main operations:

- `computeMST()`
- `displayMST()`
- `verifyConnectivity()`

The implementation must display selected corridors and total cost.

## Module 10 — Game Loop and UI

**Main class:** `GameEngine`

**Purpose:** Coordinate the entire application.

Responsibilities:

- Initialize the game.
- Load initial data.
- Coordinate all data structures.
- Display game menus.
- Process user commands.
- Advance simulation ticks.
- Process scheduled events.
- Update fuel and credibility.
- Detect game-ending conditions.
- Save the final result.

The GameEngine integrates Modules 1–9 and Module 11.

## Module 11 — File Persistence

**Main class:** `LeaderBoard`

**Purpose:** Load game data and save completed game results.

Main operations:

- `loadFlights()`
- `loadCrew()`
- `loadAirspace()`
- `loadScenario()`
- `saveResult()`
- `displayLeaderboard()`

The module reads the required text files and appends completed game results to the leaderboard.

---

# 6. Data Structure Responsibilities

| Data Structure | Used By | Purpose |
|---|---|---|
| Singly Linked List | Registration | Store active flights |
| Hash Table | Registration | Fast callsign lookup |
| Queue | EmergencyLanding | Normal arrivals |
| Min-Heap | EmergencyLanding | Emergency priority |
| Stack | CommandHistory | Undo and redo |
| Doubly Linked List | CommandHistory | Command history |
| Binary Search Tree | Flight Manifest | Ordered flight index |
| AVL Tree | Balanced Flight Index | Balanced flight index |
| Graph | SpaceGraph | Airspace representation |
| Custom Queue | RadarSweep | BFS traversal |

---

# 7. Flight Record Ownership

Registration is the owner of active Flight objects.

Other modules store non-owning pointers to those same objects.

| Component | Responsibility |
|---|---|
| Registration | Owns active Flight objects |
| Linked List | Maintains flight records |
| Hash Table | Stores pointers for lookup |
| BST | Maintains ordered flight pointers |
| AVL | Maintains balanced flight pointers |
| EmergencyLanding | Maintains pending flight pointers |
| GameEngine | Coordinates changes across structures |

**Important memory-management rule:**

Before deleting a Flight object, remove its pointer from every structure that references it.

This prevents:

- Dangling pointers.
- Double deletion.
- Memory leaks.
- Access to deleted objects.

---

# 8. Module Integration

```text
                         main.cpp
                            |
                            v
                         GameEngine
                            |
        +-------------------+-------------------+
        |                   |                   |
        v                   v                   v
   Registration      EmergencyLanding      CommandHistory
        |                   |                   |
        v                   v                   v
   Flight List           Queue + Heap       Undo / Redo
   Hash Table
        |
        v
   Shared Flight Records
        |
        +-------------------+-------------------+
        |                   |                   |
        v                   v                   v
       BST                 AVL              SpaceGraph
                                                |
                                  +-------------+-------------+
                                  |             |             |
                                  v             v             v
                              RadarSweep   RouteFinder    RadarMST

                            GameEngine
                                |
                                v
                            LeaderBoard
```

---

# 9. Game Data Files

| File | Type | Purpose |
|---|---|---|
| `flights.txt` | Input | Initial flight records |
| `crew.txt` | Input | Crew records |
| `airspace.txt` | Input | Airspace network |
| `scenario.txt` | Input | Scheduled events |
| `rules.txt` | Input | Game rules |
| `about.txt` | Input | Game information |
| `gamemenu.txt` | Input | Menu content |
| `leaderboard.txt` | Output | Saved game results |

## Current file formats

### Flights

The flight file uses pipe-separated fields:

```text
Callsign|Type|Airline|From|To|Passengers|Fuel|CurrentSector|AssignedRunway|Priority|ArrivalTick
```

### Airspace

```text
From|To|WeightTicks
```

### Crew

```text
EmployeeID|Name|Role|AssignedCallsign
```

### Scenario

```text
Tick|Type|Target|AircraftType|Airline|Origin|Destination|Passengers|Fuel|CurrentSector|AssignedRunway|Priority|ArrivalTick
```

Non-SPAWN events use only the fields relevant to that event.

### Rules

Rules use key-value pairs:

```text
Max Ticks = 30
Starting Credibility = 100
```

### Leaderboard

The required result format is:

```text
#|CRO|Result|Cred|Ticks|Crash|Hijack|Breach|Date
```

---

# 10. Current Implementation Status

This section describes the implementation status based on the current repository review. A module being present does not automatically mean every assignment requirement has been fully tested.

| Module | Component | Current Status |
|---|---|---|
| 1 | Registration | Implemented; integration and memory checks ongoing |
| 2 | EmergencyLanding | Implemented; priority refresh and dispatch integration present |
| 3 | CommandHistory | Implemented; undo/redo integration requires verification |
| 4 | BST Flight Manifest | Implemented; integration requires verification |
| 5 | AVL Flight Index | Implemented; missing functionality and integration being reviewed |
| 6 | SpaceGraph | Implemented; integration requires verification |
| 7 | RadarSweep | Implemented; gameplay behavior requires testing |
| 8 | RouteFinder | Implemented; route correctness requires testing |
| 9 | RadarMST | Implemented; MST demonstrations require testing |
| 10 | GameEngine | Integration and gameplay testing ongoing |
| 11 | LeaderBoard | File loading and result persistence implemented; validation ongoing |

**Status definitions:**

- Implemented: Corresponding implementation exists in the repository.
- Integration ongoing: The component exists but its interaction with the complete game still needs verification.
- Testing required: Correctness has not yet been established through complete test cases.

---

# 11. Current GameEngine Responsibilities

The GameEngine currently coordinates:

- Registration.
- EmergencyLanding.
- CommandHistory.
- BST flight manifest.
- AVL flight index.
- SpaceGraph.
- RadarSweep.
- RouteFinder.
- LeaderBoard.

Its responsibilities include:

1. Loading initial game data.
2. Initializing flight indexes and landing structures.
3. Displaying the game menu.
4. Processing user commands.
5. Processing scheduled scenario events.
6. Updating flight fuel.
7. Advancing simulation ticks.
8. Updating credibility and game statistics.
9. Detecting win and lose conditions.
10. Saving the game result.

## Important integration requirements

When a new flight is registered, all relevant indexes and landing structures must be updated.

When a flight lands or crashes, all structures referencing that Flight must be updated before the object is deleted.

When a flight's priority changes, its position in the emergency queue or heap must be refreshed.

When an airspace corridor is disabled, RouteFinder must use the updated graph.

---

# 12. Important Issues to Verify

The following are known areas requiring additional verification from the latest code review.

| Area | Issue to Verify |
|---|---|
| GameEngine | Crashed flights must not remain in active indexes or landing structures |
| EmergencyLanding | Heap capacity and insertion failure handling |
| Cyber events | Player counteraction must correspond to an active cyber incident |
| Hijack events | Failed interception and escalation penalties |
| Scenario processing | Event types, ordering, and invalid data validation |
| LeaderBoard | Crew capacity handling and file validation |
| Rules | All configured rule values should be applied consistently |
| File paths | Data files must resolve correctly from the executable's working directory |
| Memory management | No dangling Flight pointers after removal or landing |

These are review targets, not claims that every issue has already been fixed or reproduced.

---

# 13. Build and Run

The project uses CMake and C++17.

## Build on Linux

From the repository root:

```bash
cmake -S . -B build
cmake --build build
```

## Run

```bash
cd build
./MayDay404
```

The build system copies the `application/data/` directory beside the executable.

Running from the build directory ensures that relative paths such as `data/flights.txt` resolve correctly.

---

# 14. Testing Strategy

Each module should be tested independently before full integration.

| Module | Important Tests |
|---|---|
| Registration | Insert, search, duplicate callsign, removal, hash statistics |
| EmergencyLanding | FIFO order, heap priority, arrival-time tie-break |
| CommandHistory | Log, undo, redo, empty history |
| BST | Insert, search, remove, traversal, height |
| AVL | Rotations, insert, search, remove, height |
| SpaceGraph | Add sectors, add/remove corridors, adjacency structures |
| RadarSweep | BFS, DFS, reachability, missing-flight search |
| RouteFinder | Shortest route, unreachable destination, disabled corridor |
| RadarMST | MST edges, total cost, connectivity |
| GameEngine | Events, ticks, fuel, landing, win/lose |
| LeaderBoard | Loading, invalid files, saving, displaying results |

Recommended testing order:

```text
Individual Data Structure Tests
              |
              v
Individual Module Tests
              |
              v
Module Integration Tests
              |
              v
GameEngine Tests
              |
              v
Complete Game Demonstration
```

---

# 15. Technical Restrictions

The project must demonstrate custom data structure implementations.

| Area | Requirement |
|---|---|
| Language | C++17 |
| Linked Lists | Custom implementation |
| Stack | Custom implementation |
| Queue | Custom implementation |
| Heap | Custom implementation |
| Hash Table | Linear probing |
| BST | Custom implementation |
| AVL | Custom implementation |
| Graph | Adjacency list and matrix |
| BFS / DFS | Implemented from scratch |
| Dijkstra | Implemented from scratch |
| MST | Prim or Kruskal |
| Memory | Proper dynamic memory management |
| Persistence | Text-file input/output |

Avoid replacing required custom data structures with STL containers such as `std::vector`, `std::list`, `std::queue`, `std::priority_queue`, or `std::map`.

Ordinary standard-library facilities such as `std::string`, `std::ifstream`, and `std::ofstream` can be used where appropriate.

---

# 16. Team Collaboration

The project is maintained in one shared GitHub repository.

All team members should:

- Work using their own GitHub accounts.
- Make meaningful commits for their contributions.
- Coordinate shared class interfaces.
- Avoid independently changing shared structures without discussion.
- Test their modules before integration.
- Review memory ownership and pointer usage.
- Keep documentation synchronized with the source code.

## Integration rule

Registration, EmergencyLanding, BST, AVL, SpaceGraph, and GameEngine are important shared components.

Changes to their interfaces should be communicated to the other team members before integration.

---

# 17. Final Development Principle

This document serves two purposes:

1. It describes the assignment's complete architecture and expected functionality.
2. It records the actual implementation progress of the repository.

The proposed architecture must not be confused with implemented code.

Whenever a new file is added, a module is completed, or an interface changes, update this document accordingly.

A module should only be marked fully complete after its required operations, memory management, independent tests, and integration have been verified.
