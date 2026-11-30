# Intelligent Drone Fleet Management System

A modular C++ console application for a college DSA project. This is strictly a
software simulation: it does not communicate with or control physical drones,
GPS, IoT devices, or external services.

## Build and run

The source is compatible with C++11 or newer and has no third-party
dependencies. The project contains seven `.cpp` files; compile all of them
together because they provide implementations used by `main.cpp`.

With MinGW-w64 installed and `g++` available in the VS Code terminal:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp Drone.cpp Mission.cpp Graph.cpp Fleet.cpp MissionManager.cpp Routing.cpp -o drone_fleet.exe
.\drone_fleet.exe
```

### Build and run from VS Code

Open this project folder in VS Code and install the Microsoft C/C++ extension.
Use **Terminal > Run Build Task** (or press **Ctrl+Shift+B**) and choose
**Build Drone Fleet**. The task compiles the whole project into
`drone_fleet.exe` in the project folder. To run it, open a VS Code terminal and
enter `.\drone_fleet.exe`.

To build and start it under the debugger, select **Drone Fleet** in the Run and
Debug panel and press **F5**. This launch configuration expects MinGW `gdb`
to be available on `PATH`, as it is for `g++`.

## Project modules

- `Drone`: encapsulates drone identity, location, battery, status, and
  capabilities.
- `Mission`: stores a mission's route, priority, battery requirement,
  capability, and lifecycle status.
- `Graph`: stores locations and two-way weighted routes in an adjacency list;
  provides BFS, DFS, and Dijkstra shortest paths.
- `Routing`: provides the route-calculation interface used by the application.
- `Fleet`: stores drones in a vector and maintains a hash index for lookup,
  status changes, and battery sorting.
- `MissionManager`: stores missions in a vector and hash index, stages pending
  IDs in a FIFO queue, and schedules all staged work with a priority queue.
- `main.cpp`: validates console input, loads sample records, displays a live
  dashboard and grouped operation menus, explains mission assignment and route
  results, and simulates mission completion.

The console UI starts with a mission-control screen and then shows current
fleet and graph statistics. Drone and mission records use bordered tables;
operations pause with **Press Enter to continue...** before returning to their
menu. Status and outcome indicators use plain text and do not require ANSI
terminal color support.

## DSA choices and complexity

Let `V` be the number of locations, `E` the number of routes, and `n` the
number of drones or missions.

| Feature | Data structure / algorithm | Why it fits | Complexity |
|---|---|---|---|
| Drone/mission records | `vector` | Compact ordered records support table display and sorting | Indexed access O(1); search by scan O(n) |
| Drone/mission ID lookup | `unordered_map` hash index | Find records quickly without scanning the full vector | Average O(1), worst-case O(n) |
| Pending mission intake | `queue` FIFO | Retains arrival order while pending work waits to be scheduled | Front O(1), insertion/removal O(1) |
| Mission scheduling | `priority_queue` max-heap; FIFO sequence breaks ties | Always selects the highest priority, retaining arrival order for equal priorities | Top O(1), insertion/removal O(log n) |
| Location and route storage | Weighted adjacency list | Stores only actual connections, with their distances | O(V + E) storage |
| BFS and DFS | Adjacency list plus `set` of visited vertices | Visit the connected portion of a location network without revisiting nodes | O((V + E) log V); O(V) traversal/visited storage |
| Dijkstra | Adjacency list, distance maps, min-priority queue | Uses positive route weights to calculate and reconstruct a shortest path | O((V + E) log V) with the binary heap; O(V + E) auxiliary storage |
| Sorting | `std::sort` | Orders records by a useful attribute without introducing a custom sort structure | O(n log n) comparisons; O(log n) auxiliary stack space |

The graph's route entries are undirected and have positive integer weights.
The simulation estimates battery consumption as one percentage point per five
distance units, rounded up; this is a transparent simulation rule, not a
physical flight model.

## Sample data

On startup the system loads locations A-F, nine weighted routes, and:

- D1, Falcon: A, 90%, DELIVERY
- D2, Eagle: C, 70%, SURVEILLANCE
- D3, Hawk: B, 45%, DELIVERY
- M1: DELIVERY, A to F, priority 8
- M2: SURVEILLANCE, C to E, priority 10
- M3: DELIVERY, B to D, priority 5

Use **Prioritize Missions** to see M2, M1, M3 in priority order. All pending
priorities are compared, so a lower-priority FIFO entry can never jump ahead
of a higher-priority mission. The graph routes can be inspected and the
Dijkstra path is calculated from the graph at runtime, not hardcoded.

## Scenario walkthroughs

The sample data supports normal assignment, multiple suitable DELIVERY drones,
capability matching, priority ordering, and mission completion. Use these
additional menu-driven inputs to exercise failure paths:

1. **Insufficient battery:** add mission `LOWBAT`, destination `F`, priority 9,
   required battery 99%, capability `DELIVERY`. M2 (priority 10) is selected
   first, so assign and execute M2; the next assignment attempt selects
   `LOWBAT` and rejects both delivery drones for battery.
2. **Wrong capability:** add a mission requiring capability `MAPPING`; no
   sample drone supports it, so it remains pending with an explanation.
3. **No available drone:** assign missions until the matching drones are
   `ASSIGNED`, then request the next matching mission. Busy drones are rejected.
4. **Multiple priorities:** add several missions with distinct priorities and
   use **Prioritize Missions**; higher-priority missions are selected first.
5. **Multiple suitable drones:** use M1 (or a DELIVERY mission with a low
   battery requirement); eligible drones are checked in registration order.
6. **No route:** add location `Z` without connecting it, then create a mission
   whose destination is `Z`. No drone can be assigned.
7. **Successful completion:** execute M1 or M2 and view fleet status to confirm
   the drone's updated location and battery and the mission's completed status.

All text and integer inputs are checked. Duplicate IDs, out-of-range values,
unknown locations, invalid routes, missing records, and unreachable paths are
reported without terminating the application.
