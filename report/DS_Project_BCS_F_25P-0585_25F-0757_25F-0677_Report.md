# MayDay-404 — Semester Project Report

**Course:** CL2001 – Data Structures  
**Class / Section:** BCS 3 – F (Fall 2026)  
**Institution:** National University of Computer & Emerging Sciences (FAST-NUCES), Faisalabad–Chiniot Campus  
**Game Name:** MayDay-404 (Real-Time Console Aviation Simulator)  
**GitHub Repository:** `DS_Project_BCS_F_25P-0585_25F-0757_25F-0677`  
**Repository Link:** https://github.com/MuhammadFaizanAI/DS_Project_BCS_F_25P-0585_25F-0757_25F-0677  

---

## Team Members & Module Distribution

| Name | Roll Number | Designed Modules & Work Description |
|---|---|---|
| **Muhammad Faizan** | `25P-0585` | **Modules 1, 4, 7**; Module 10 & 11 integration for Flight/Crew Registry, BST Flight Manifest, Radar Sweep (BFS/DFS & Missing Flight Search), and `flights.txt`/`crew.txt` loading; overall **Project Structure**, CMake configuration, and **GitHub Repository** maintenance. |
| **Muhammad Soban** | `25F-0757` | **Modules 2, 5, 8**; Module 10 & 11 integration for Normal/Emergency Landing Dispatch, Self-Balancing AVL Flight Index, Fastest Intercept Route (Dijkstra), and `scenario.txt` event scheduling. |
| **Hassan Muavia** | `25F-0677` | **Modules 3, 6, 9**; Module 10 & 11 integration for Command History & Undo/Redo, Airspace Network Graph, Minimum Radar Coverage (Kruskal's MST), `airspace.txt` loading, and sorted `leaderboard.txt` persistence. |

---

## Table of Contents

1. Introduction  
2. System Architecture & Module Design  
   2.1 Modules Owned by Muhammad Faizan (1, 4, 7 & Integration)  
   2.2 Modules Owned by Muhammad Soban (2, 5, 8 & Integration)  
   2.3 Modules Owned by Hassan Muavia (3, 6, 9 & Integration)  
   2.4 Shared Integration: Module 10 (Game Loop & UI) and Module 11 (File Persistence)  
3. Changes, Profiles, and Data Files Used  
   3.1 Input and Output Text Files  
   3.2 Aircraft, Pilot, Airspace, and Threat Profiles  
   3.3 Design Improvements & Documented Adjustments  
4. Individual Team Contributions  
5. Key Learnings  
6. Project Limitations  
7. Verification & Output Screenshot Placeholders  

---

## 1. Introduction

**MayDay-404** is a single-player, menu-driven, console-based Air Traffic Control (ATC) simulation game built in **C++17** using custom data structures implemented from scratch without built-in STL containers. The player acts as the **Chief Routing Officer (CRO)** of BlackBox Airline during an island-wide aviation crisis across BitLand's airspace.

Each turn advances the simulation by **1 tick** (representing **30 simulated seconds**), up to a maximum of **30 ticks** (15 simulated minutes). During each turn, the CRO may issue up to **2 action-consuming commands**—such as clearing flights for landing runways, rerouting aircraft around emergencies, intercepting hijacked or hostile military aircraft, countering cyber intrusions, searching for missing flights, or running network diagnostics—while free status and manifest views do not consume actions. Every core behavior in the simulation is directly driven by integrated data structures: linked lists and linear-probing hash tables manage active aircraft ownership and $O(1)$ average lookup; a FIFO queue and two-field min-heap govern landing dispatch priority; doubly-linked lists and stacks power command logging and undo/redo; BST and AVL trees maintain ordered and balanced flight manifests; and a dual-representation weighted graph drives BFS/DFS radar sweeps, Dijkstra's shortest-path routing, and Kruskal's Minimum Spanning Tree radar coverage.

---

## 2. System Architecture & Module Design

To enforce clean modularity and clear pointer ownership, active `Flight` records are owned exclusively by **Module 1 (`Registration`)**, while all indexing and dispatch structures store non-owning pointers that are synchronized whenever a flight spawns, changes priority, lands, or crashes.

### 2.1 Modules Owned by Muhammad Faizan (`25P-0585`)

- **Module 1 — Aircraft and Crew Registry (`Registration`):**  
  Maintains all active aircraft records in a custom **Singly-Linked List** (`FlightLinkedList`) allocated dynamically and freed cleanly upon landing or destruction. Provides fast callsign lookup via a custom **Hash Table with Linear Probing** (`FlightHashTable`) of prime size `101`, using tombstone deletion and tracking load factor, total collisions, and longest probe chain. Crew records (`Crew`) are stored in a dynamically resizable array.
- **Module 4 — Flight Manifest (`FlightManifest` / `BSTflight`):**  
  Maintains an ordered flight manifest keyed by callsign in a custom **Binary Search Tree** supporting insertion, search, removal (handling leaf, single-child, and two-child successor cases), alphabetical in-order traversal, and tree height calculation.
- **Module 7 — Radar Sweep (`RadarSweep`):**  
  Implements **Breadth-First Search (BFS)** using a custom circular array queue (`IntQueue`) to print airspace sectors level-by-level and identify sectors within 2 hops of the Control Tower, and **Depth-First Search (DFS)** using a custom array stack (`IntStack`). Also implements `isReachable()` and `searchMissingFlight()` to trace BFS rescue paths from the Control Tower to a missing aircraft's last known sector.
- **Module 10 & 11 Integration + Repository Governance:**  
  Implemented the registration, search, manifest, crew display, BFS/DFS radar sweep, and missing-flight search flows inside `GameEngine`; integrated `loadFlights()` and `loadCrew()` from `LeaderBoard`; and designed and maintained the repository folder hierarchy, `CMakeLists.txt`, `Project_Structure.md`, `README.md`, and GitHub collaboration workflow.

### 2.2 Modules Owned by Muhammad Soban (`25F-0757`)

- **Module 2 — Landing & Emergency Dispatch (`EmergencyLanding`):**  
  Separates routine arrivals into a custom **Linked-List FIFO Queue** (`Queue<Flight*>`) and urgent incidents into a custom **1-Indexed Array-Based Min-Heap** (`MinHeap<HeapNode>`) with dynamic resizing. The heap compares both `priorityLevel` (1 = War through 8 = Mechanical) and `arrivalTick` as a tiebreaker so earlier emergencies are dispatched first, while `refreshEmergencyPriorities()` and `removePendingFlight()` keep both structures synchronized when flight states change.
- **Module 5 — Balanced Flight Index (`FlightIndex` / `AVLflight`):**  
  Maintains the same callsign index as a **Self-Balancing AVL Tree** supporting insertion, deletion, search, in-order traversal, and height calculation. Single rotations (`rotateLeft`, `rotateRight`) and double rotations (`rotateLeftRight`, `rotateRightLeft`) keep tree height logarithmic even when callsigns arrive in sorted or prefixed batches, allowing direct height comparison against the unbalanced BST.
- **Module 8 — Fastest Intercept Route (`RouteFinder`):**  
  Implements **Dijkstra's Shortest-Path Algorithm** from scratch over the airspace adjacency matrix using a custom binary min-heap (`MinHeap`) and full **parent-pointer reconstruction** (`parent[]`) to output the exact sector sequence, hop count, and total travel time in ticks via `findFastestRoute()` and `printRoute()`.
- **Module 10 & 11 Integration:**  
  Integrated `loadScenario()` event parsing and scheduled tick execution (`SPAWN`, `HIJACK`, `CYBER`, `FUEL`, `MEDICAL`, `WEATHER`, `MECHANICAL`, `MISSING`, `WAR`), emergency-first landing dispatch, flight clearing (`[07]`), flight rerouting (`[08]`), automatic hop-by-hop flight movement along Dijkstra paths, and BST vs. AVL height comparison (`[22]`).

### 2.3 Modules Owned by Hassan Muavia (`25F-0677`)

- **Module 3 — Command History & Undo (`CommandHistory`):**  
  Logs every CRO and simulation action in a custom **Doubly-Linked List** (`CommandHistoryList`) supporting reverse-chronological display (`displayHistory()`) and last-command inspection. Uses two custom linked-list **Stacks** (`UndoStack` for undo and redo) storing `FlightState` snapshots (`assignedRunway`, `priorityLevel`, `currentSector`, `status`, `emergencyStartTick`, `clearedForLanding`, `rerouted`) so status-changing commands (`[07]`–`[10]`) can be undone and redone accurately.
- **Module 6 — Airspace Network (`SpaceGraph`):**  
  Models BitLand's sectors, runways, and weighted corridors using **both** a dynamic **Adjacency List** (linked `GraphNode` chains for traversal) and a dynamic **2D Adjacency Matrix** (for $O(1)$ edge-weight lookup inside Dijkstra), with automatic capacity doubling (`resizeStorage()`), bidirectional corridor insertion/removal, and file loading.
- **Module 9 — Minimum Radar Coverage (`RadarMST`):**  
  Computes the minimum-cost radar coverage network using **Kruskal's Algorithm** from scratch, featuring a custom **Insertion Sort** (`sortEdges()`), **Union-Find with Path Compression and Union by Rank**, total cost calculation, and `verifyConnectivity()` (which removes each MST edge individually and runs BFS to prove every selected corridor is essential).
- **Module 10 & 11 Integration:**  
  Integrated `loadAirspace()`, `saveResult()`, and `displayLeaderboard()` (with custom insertion sorting by Result, Credibility, Ticks, and Date); wired command logging and snapshot undo/redo (`[12]`) into `GameEngine`; implemented cyber-attack corridor disabling/restoration (`[11]`); and integrated `RadarMST` (`[21]`).

### 2.4 Shared Integration: Module 10 (`GameEngine` & UI) and Module 11 (`LeaderBoard`)

Module 10 (`GameEngine`, `MenuUI`, `DisplayUI`) unifies all nine core modules into a coherent turn-based loop with a Main Menu (`[1]`–`[5]`), CRO no-space name validation, 2-actions-per-turn enforcement, separate missing-flight roster tracking with credibility thresholds, escalation timers for every emergency priority, credibility gains/penalties (capped at `200`), and a final Win/Lose modal. Module 11 (`LeaderBoard`) handles startup file ingestion and persistent sorted leaderboard updates across sessions.

---

## 3. Changes, Profiles, and Data Files Used

### 3.1 Input and Output Text Files (`application/data/`)

| File | Mode | Purpose & Format |
|---|---|---|
| `flights.txt` | Input | Initial active flights (`Callsign\|Type\|Airline\|From\|To\|Passengers\|Fuel\|CurrentSector\|AssignedRunway\|Priority\|ArrivalTick`). |
| `crew.txt` | Input | Crew member assignments (`EmployeeID\|Name\|Role\|AssignedCallsign`). |
| `airspace.txt` | Input | Weighted airspace corridors (`From\|To\|WeightTicks`). |
| `scenario.txt` | Input | Time-triggered `SPAWN`, `HIJACK`, `CYBER`, `FUEL`, `MEDICAL`, `WEATHER`, `MECHANICAL`, `MISSING`, and `WAR` events. |
| `rules.txt` | Input | Game rules (`Max Ticks = 30`, `Starting Credibility = 100`, win/lose rules, and credibility thresholds). |
| `about.txt` | Input | Team member names, roll numbers, course, and section information. |
| `mainmenu.txt` | Input | Startup Main Menu layout (`[1]`–`[5]`). |
| `gamemenu.txt` | Input | In-game CRO command menu (`[01]`–`[24]`). |
| `leaderboard.txt` | Output | Persistent mission history (`#\|CRO\|Result\|Cred\|Ticks\|Crash\|Hijack\|Breach\|Date`). |

### 3.2 Game World Profiles

- **Aircraft & Crew:** Initialized with commercial/regional flights `BB-876` (Airbus A320neo, 165 passengers, `Air Segment (North)` $\rightarrow$ `Runway 04 (East)`) and `BB-437` (Viking DHC-8, 60 passengers, `Cache Fly (East)` $\rightarrow$ `Runway 09 (North)`), crewed by `Capt. M.M. Alam`, `Capt. Rashid Minhas`, and `Ms. Hina Tariq`, plus dynamically spawned hostile/NorthAir flights `NA-640` and `NA-429` during later ticks.
- **Airspace & Runways:** Includes `Control Tower`, `Air Segment (North)`, `Syntax Sector (West)`, `Cache Fly (East)`, `Holding Pattern Delta`, `Alpha Tree (South)`, `Restricted Zone`, emergency-capable runways `Runway 12 (West)` and `Runway 09 (North)`, and standard runways `Runway 04 (East)` and `Runway 17 (South)`.
- **Emergencies & Missing Flights:** Supports all nine priority tiers (1 = War through 9 = Normal) and dedicated missing-flight profiles (`MH370`, `PK404`, `FT739`, `GA542`) with tick windows and credibility thresholds.

### 3.3 Design Improvements & Documented Adjustments

1. **Airspace Topology Correction:** `airspace.txt` was updated so `Restricted Zone` connects exclusively through `Alpha Tree (South)` and includes `Runway 17 (South)`, satisfying the manual's single-entry isolation rule for `Restricted Zone`.
2. **Emergency-First Dispatch:** In `EmergencyLanding::processNextLanding()`, emergency arrivals in the Min-Heap are dispatched ahead of normal arrivals in the FIFO Queue to reflect ATC safety priorities.
3. **Resilient File Parsing & Leaderboard Sorting:** Added CRLF trimming across all file readers, safe newline/header validation in `saveResult()`, and custom insertion sorting in `displayLeaderboard()`.
4. **Cross-Platform CMake Build:** Configured `CMakeLists.txt` with C++17 and automatic copying of `application/data` into the build output directory for both Linux and Windows Visual Studio.

---

## 4. Individual Team Contributions

### Muhammad Faizan (`25P-0585`)
I designed and maintained the overall project structure, CMake build configuration, documentation (`README.md`, `Project_Structure.md`), and shared GitHub repository workflow for the team. I implemented Module 1 (`Registration`), combining a dynamically allocated singly-linked list (`FlightLinkedList`) that owns all `Flight` objects with a prime-sized (`101`) linear-probing hash table (`FlightHashTable`) tracking load factor, collisions, and probe chains, along with dynamic crew storage. I built Module 4 (`FlightManifest` / `BSTflight`) for alphabetical manifest indexing and Module 7 (`RadarSweep`), implementing BFS with a custom circular queue, DFS with a custom stack, sector reachability checks, and missing-flight path tracing. Within Modules 10 and 11, I integrated `loadFlights()` and `loadCrew()` along with aircraft/crew registration, callsign search, manifest display, BFS/DFS sweeps, and missing-flight search inside `GameEngine`.

### Muhammad Soban (`25F-0757`)
I implemented Module 2 (`EmergencyLanding`), integrating a custom linked-list FIFO queue (`Queue<Flight*>`) for normal arrivals and a resizable 1-indexed array Min-Heap (`MinHeap<HeapNode>`) that prioritizes emergencies using both `priorityLevel` and `arrivalTick`, plus priority-refresh and pending-flight removal helpers. I developed Module 5 (`FlightIndex` / `AVLflight`), implementing a self-balancing AVL tree with all four rotations (LL, RR, LR, RL) for insertion and deletion so index height remains logarithmic for sorted callsigns. I also built Module 8 (`RouteFinder`), writing Dijkstra's shortest-path algorithm from scratch with a custom min-heap and parent-pointer tracing to compute and print fastest runway routes. Within Modules 10 and 11, I integrated `loadScenario()` event parsing, scheduled tick execution (`SPAWN`, emergencies, `WAR`), flight clearing and rerouting (`[07]`–`[08]`), hop-by-hop flight movement, and BST/AVL height comparison (`[22]`).

### Hassan Muavia (`25F-0677`)
I implemented Module 3 (`CommandHistory`), combining a doubly-linked list (`CommandHistoryList`) for reverse-order command logs with dual linked-list stacks (`UndoStack`) storing `FlightState` snapshots to support undo and redo on CRO commands. I designed and implemented Module 6 (`SpaceGraph`), maintaining both a linked adjacency list and a dynamically resizable 2D adjacency matrix for constant-time weight lookups and live corridor removal/restoration during cyber incidents. I built Module 9 (`RadarMST`), implementing Kruskal's algorithm from scratch using custom insertion sort, Union-Find with path compression and union by rank, and BFS-based edge-removal verification (`verifyConnectivity()`). Within Modules 10 and 11, I integrated `loadAirspace()`, `saveResult()`, and custom-sorted `displayLeaderboard()` along with command logging, undo/redo (`[12]`), cyber defense (`[11]`), and MST coverage generation (`[21]`).

---

## 5. Key Learnings

### Muhammad Faizan (`25P-0585`)
Building custom linear, tree, and hash structures without STL deepened my understanding of pointer ownership, tombstone probing, and preventing dangling pointers when deleting shared records across multiple indexes. I also learned how CMake, clean header/source separation, and disciplined GitHub branching and commit practices keep a multi-developer C++ codebase maintainable.

### Muhammad Soban (`25F-0757`)
Implementing the Min-Heap, AVL rotations, and Dijkstra's shortest-path algorithm from scratch clarified how theoretical time complexities ($O(\log n)$ and $O(V^2)$ / $O(E \log V)$) translate directly into responsive simulation logic. Debugging priority-refresh synchronization and scenario event timing also strengthened my skills in state-driven C++ testing.

### Hassan Muavia (`25F-0677`)
Maintaining dual adjacency list and adjacency matrix representations alongside Kruskal's MST and Union-Find taught me the trade-offs between sparse traversal and constant-time edge lookups. Implementing snapshot-based undo/redo stacks and robust file persistence also reinforced careful memory cleanup and defensive input validation.

---

## 6. Project Limitations

### 6.1 Console-Only Interface and Turn-Based Time Simulation
The application runs strictly in a text-based console and simulates time in discrete 30-second ticks after every 2 CRO actions or manual tick advance, rather than providing a graphical radar UI or continuous asynchronous real-time timer.

### 6.2 Fixed Scenario Array Capacity and Deterministic Event Ordering
`LeaderBoard` stores up to `100` `ScenarioEvent` records in a fixed-size array and executes events sequentially in the order defined in `scenario.txt`, which limits infinite procedural mission generation without modifying or extending the scenario file.

### 6.3 Discrete One-Hop-Per-Tick Movement Model
Cleared aircraft advance one graph hop per simulation tick along their shortest route regardless of aircraft speed category (subsonic vs. turboprop vs. supersonic) or edge weight differences, simplifying fuel consumption relative to real-world flight physics.

### 6.4 Single Active Cyber Incident Tracking
`GameEngine` tracks one active `CyberAlert` at a time (`activeCyber`); if a second cyber event fires before the first is resolved, it overwrites the active cyber state rather than queuing concurrent multi-sector cyber intrusions.

---

## 7. Verification & Output Screenshot Placeholders

*(Insert your console and `.txt` file screenshots in the Word document below each caption as required by Section 5.4 of the manual.)*

- **Figure 1:** `mainmenu.txt` & Main Menu execution with CRO no-space validation (`[ATC Error]`).
- **Figure 2:** Live Radar Header, Active Flights, and `gamemenu.txt` options `[01]`–`[24]`.
- **Figure 3:** Output of `[15]` Flight Records (Hash Table stats, BST & AVL In-Order Traversals) and `[22]` BST vs. AVL Height Comparison.
- **Figure 4:** Output of `[17]` BFS Radar Sweep, `[18]` DFS Sector Traversal, and `[19]` Missing Flight Search.
- **Figure 5:** Output of `[20]` Dijkstra Fastest Route to Runway and `[21]` Kruskal Minimum Radar Coverage (`PASS: Every MST edge is essential`).
- **Figure 6:** Scenario Emergency Handling (`HIJACK`, `CYBER`, `WAR`), `[12]` Undo/Redo, Win/Lose End Modal, and Sorted `leaderboard.txt` Display.
- **Figure 7:** Input Data Files (`flights.txt`, `crew.txt`, `airspace.txt`, `scenario.txt`, `rules.txt`, `about.txt`).
