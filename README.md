# AeroControl — Airport Runway Control Simulator
Data Structures project | Institute of Space Technology
Hooran Zaman Kiyani (251301044)

## Run in Qt Creator
1. Extract the ZIP. Install Qt 6 Desktop (MinGW or MSVC kit) if needed.
2. In Qt Creator choose File > Open File or Project and select CMakeLists.txt.
3. Select an installed Desktop kit, click Configure Project, then the green Run button.
4. No Python, database, or extra Qt modules are required.

## Demo
Register flights using Flight registry; selecting Landing or Takeoff adds the flight to its respective queue automatically. Add three or more flights. Use Emergency control to give a waiting flight a priority (3 highest), or cancel a waiting flight. In Runway operations, click Assign next available runway. Repeat to fill runways. Complete an assigned flight to release its runway. Overview shows runway status and counters. Flight history provides Previous/Next navigation; Recent operations displays newest events first. Search by Flight ID in Flight registry.

## Code flow
main.cpp: Qt widgets and callbacks -> Airport methods in separate .cpp files declared in Airport.h -> manually implemented data structures -> refresh() updates UI.
Registry: singly linked list, stores stable flight records, linear ID search.
Queue: linked waiting nodes, FIFO for equal priority; pop on assignment, arbitrary remove on cancellation or emergency transfer.
PriorityQueue: stable descending priority queue, priority 3 before 2 before 1.
Runways: circular linked list of three runways, cursor rotates after successful assignment.
History: doubly linked list, copied completed records, previous/next traversal.
Stack: linked LIFO operation log.
std::vector is used only to export snapshots to Qt tables, not as the primary data structure
