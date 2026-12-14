# AeroControl — Airport Runway Control Simulator
Data Structures project | Institute of Space Technology
Walija Munir (251301031), Aisha Arshad (251301035), Hooran Zaman Kiyani (251301044)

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
std::vector is used only to export snapshots to Qt tables, not as the primary data structure.

## Simulation decisions
Three runways, manual assignment and completion, alternating normal landing/takeoff queues when both contain flights. Emergency flights are always selected first. Registering automatically requests the selected operation. Assigned flights leave the waiting queue at assignment; completion releases the runway and updates the registry/history. Cancelled flights remain in the registry with their status. Data is session-only, as persistence was not requested. This is an educational simulation, not operational aviation software.

## Verification
Backend test: configure with `cmake -S . -B build-test -DBUILD_GUI=OFF`, build with `cmake --build build-test`, and run `ctest --test-dir build-test --output-on-failure`. In Qt Creator select AeroControl as the run target, not BackendTest. Qt GUI compilation and runtime are not verified because Qt development libraries were unavailable in the creation environment.
