# MayDay-404
### Air Traffic Control and Emergency Landing Simulation

MayDay-404 is a C++17 console-based air traffic control simulation developed as a Data Structures course project. It simulates aircraft movement, runway assignments, emergency handling, airspace navigation, and air traffic management through an interactive Control Room Operator (CRO) interface.

The system uses custom data structures and graph algorithms to manage normal arrivals, prioritize emergency flights, calculate routes, and maintain flight records throughout a 30-tick simulation.

---

## Team Members

| Name | Roll Number |
|---|---|
| Muhammad Faizan | 25P-0585 |
| Muhammad Soban | 25F-0757 |
| Hassan Muaviya | 25F-0677 |

---

## Project Objectives

- Simulate an air traffic control environment.
- Manage normal and emergency aircraft arrivals.
- Implement custom data structures for flight management.
- Prioritize emergency flights according to their severity.
- Calculate efficient routes through an airspace network.
- Track aircraft status, fuel, and landing progress.
- Maintain flight records and simulation statistics.
- Demonstrate practical applications of Data Structures and Algorithms.

---

## Key Features

### Aircraft Management
- Register and search aircraft.
- Manage normal and emergency arrivals.
- Track aircraft location, fuel, status, and assigned runway.
- Maintain active flight records.

### Landing Management
- Process normal arrivals using FIFO ordering.
- Handle emergency arrivals using priority-based dispatch.
- Assign and change runways.
- Move cleared aircraft along calculated routes.
- Safely land aircraft and update simulation statistics.

### Emergency Management
The simulation supports multiple emergency categories:

| Priority Level | Emergency |
|---|---|
| 1 | War |
| 2 | Hijack |
| 3 | Cyber Attack |
| 4 | Missing Aircraft |
| 5 | Fuel |
| 6 | Medical |
| 7 | Weather |
| 8 | Mechanical |

Emergency handling includes priority updates, resolution tracking, and credibility management.

### Airspace Navigation
- Represent airspace as a weighted graph.
- Find routes between sectors.
- Perform BFS and DFS traversals.
- Calculate fastest routes using Dijkstra's algorithm.
- Generate minimum radar coverage using a spanning-tree approach.

### Simulation System
- 30-tick maximum simulation.
- Up to two CRO actions per turn.
- Automatic aircraft movement during tick advancement.
- Fuel consumption tracking.
- Crash detection and credibility penalties.
- Scenario-based events and aircraft spawning.
- Landing and emergency statistics.

---

## Data Structures Used

| Data Structure | Application |
|---|---|
| Custom Queue | FIFO management of normal arrivals |
| Custom Min-Heap | Emergency flight priority management |
| Linked List | Flight registry and dynamic flight management |
| Hash Table | Efficient flight record lookup |
| Binary Search Tree (BST) | Organized flight record storage and searching |
| AVL Tree | Balanced flight record storage and searching |
| Graph (Adjacency List) | Airspace sectors and connections |

### Emergency Priority Handling

Emergency flights are organized using a custom min-heap. Lower priority numbers represent more urgent emergencies.

When processing the next landing:
1. The normal arrival queue is checked first.
2. If the normal queue is non-empty, its next flight is dequeued.
3. Otherwise, the highest-priority emergency flight is extracted from the heap.
4. Flights with equal emergency priority are ordered by earlier arrival time.

---

## Algorithms Implemented

| Algorithm | Purpose |
|---|---|
| Breadth-First Search (BFS) | Radar sweep and missing aircraft search |
| Depth-First Search (DFS) | Sector traversal |
| Dijkstra's Algorithm | Fastest route calculation |
| Minimum Spanning Tree | Minimum radar coverage |
| BST Operations | Flight record insertion, searching, and deletion |
| AVL Rotations | Maintaining balanced search tree operations |
| Heap Operations | Emergency priority management |

------

## System Flowcharts

### 1. Overall Simulation Workflow
![Overall Simulation Workflow](docs/flowcharts/overall-workflow.png)

### 2. Flight Landing and Emergency Management
![Flight Landing and Emergency Management](docs/flowcharts/landing-management.png)

### 3. Airspace Navigation and Graph Algorithms
![Airspace Navigation and Graph Algorithms](docs/flowcharts/airspace-navigation.png)

## Project Structure

```text
DS_Project_BCS_F_25P-0585_25F-0757_25F-0677/
│
├── application/
│   ├── include/
│   │   ├── data_structures/
│   │   ├── game/
│   │   ├── models/
│   │   ├── modules/
│   │   └── ui/
│   │
│   ├── src/
│   │   ├── game/
│   │   ├── modules/
│   │   └── main.cpp
│   │
│   └── data/
│       ├── flights.txt
│       ├── crew.txt
│       ├── airspace.txt
│       ├── scenario.txt
│       ├── rules.txt
│       ├── mainmenu.txt
│       ├── gamemenu.txt
│       ├── about.txt
│       └── leaderboard.txt
│
├── report/
├── CMakeLists.txt
├── README.md
└── LICENSE
```

---

## Technologies and Requirements

- **Programming Language:** C++
- **C++ Standard:** C++17
- **Build System:** CMake
- **Compiler:** MSVC, GCC, or another compatible C++17 compiler
- **Interface:** Console-based

Make sure CMake and a compatible C++17 compiler are installed before building the project.

---

## Build Instructions

Open a terminal in the project root directory (the directory containing `CMakeLists.txt`).

### Step 1: Configure the project

```bash
cmake -S . -B build
```

### Step 2: Build the project

```bash
cmake --build build
```

---

## Run Instructions

### Windows

```powershell
.\build\MayDay404.exe
```

Depending on the CMake generator and build configuration, the executable may instead be located inside a configuration-specific directory such as `build/Debug/`.

### Linux

```bash
./build/MayDay404
```

---

## How to Play

Start the application and select **New Game** from the main menu.

Enter a CRO name when prompted. The application loads the flight, crew, airspace, and scenario data.

### Main Menu

| Option | Function |
|---|---|
| 1 | New Game |
| 2 | View Leaderboard |
| 3 | About |
| 4 | Rules |
| 5 | Exit |

### In-Game Menu

| Option | Function |
|---|---|
| 01 | Register Aircraft |
| 02 | Register Crew Member |
| 03 | Search Flight by Call Sign |
| 04 | Add Normal Arrival |
| 05 | Add Emergency Arrival |
| 06 | Process Next Landing |
| 07 | Clear Flight for Runway |
| 08 | Reroute Flight |
| 09 | Intercept Aircraft |
| 10 | Escalate Priority |
| 11 | Counter Cyber Attack |
| 12 | Undo Last Command |
| 13 | Display Pending Arrivals |
| 14 | Display Crew Members |
| 15 | Display Flight Records |
| 16 | Display Airspace Network |
| 17 | BFS Radar Sweep |
| 18 | DFS Sector Traversal |
| 19 | Search for Missing Flight |
| 20 | Find Fastest Route to Runway |
| 21 | Generate Minimum Radar Coverage |
| 22 | Compare BST and AVL Heights |
| 23 | End Turn / Advance Tick |
| 24 | Exit to Main Menu |

### Simulation Rules

- Each turn allows up to two CRO actions.
- Selecting End Turn advances the simulation by one tick.
- Cleared aircraft advance along their assigned routes.
- Aircraft fuel is consumed during simulation advancement.
- Aircraft that run out of fuel are marked as crashed.
- Successful landings increase credibility.
- Incorrect actions and crashes can reduce credibility.
- Scenario events introduce additional challenges during gameplay.

---

## Project Data Files

The simulation uses external text files stored in `application/data/`.

| File | Purpose |
|---|---|
| `flights.txt` | Initial aircraft records |
| `crew.txt` | Crew member records |
| `airspace.txt` | Airspace sectors and connections |
| `scenario.txt` | Scheduled simulation events |
| `rules.txt` | Game rules |
| `mainmenu.txt` | Main menu content |
| `gamemenu.txt` | In-game menu content |
| `about.txt` | Project information |
| `leaderboard.txt` | Saved leaderboard records |

---

## Testing and Verification

The project has been built and tested through gameplay scenarios.

Verified areas include:

- Normal landing queue processing.
- Emergency priority handling.
- Fuel emergency runway clearance.
- Hostile aircraft clearance.
- Automatic aircraft movement.
- Safe landing and credibility updates.
- Emergency resolution statistics.
- Removal of landed aircraft from flight records, BST, AVL, and hash table.
- BFS-based missing aircraft search.
- Scenario-based aircraft spawning.

---

## Future Enhancements

Possible future improvements include:

- A graphical user interface.
- More complex air traffic scenarios.
- Extended simulation statistics and reporting.
- Additional aircraft and airspace configurations.
- More advanced simulation visualization.

---

## License

See the `LICENSE` file included in this repository for licensing information.

---

**MayDay-404 — Managing the Skies Through Data Structures and Algorithms.**