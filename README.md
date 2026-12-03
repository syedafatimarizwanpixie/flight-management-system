# Flight Management System (FMS)

A C++ program that manages flight records and airport routes using three data structures: a Binary Search Tree (BST), a Max-Heap, and a Graph.

- **Module 1:** Stores and manages flight records using a Binary Search Tree.
- **Module 2:** Manages flight departures using a Max-Heap priority queue.
- **Module 3:** Manages the airport network and finds possible flight routes using a Graph.

---

## Module 1: BST Flight Database

A program that stores flight records in a Binary Search Tree, ordered by unique Flight ID.

### Features
- Add, search, and delete flights by Flight ID.
- Display all flights in ascending Flight ID order.
- Calculate flight duration and ETA.
- Mark each flight as On-Time, Early, or Delayed.
- Save to and load from `flights.txt`.
- **Surprise Feature:** When a flight is entered into the database, the system asks whether there is a person with disabilities and/or special needs on the flight so that the flight personnel can be informed.

### How to Run
1. Open `DSA Project - FMS - Module 1.cpp` in Visual Studio.
2. Build and run the program.
3. Use the menu to choose an option.

### File Format
One flight per line in `flights.txt`:

```text
101,Lahore,Karachi,PIA,09:30,11:15,1:45/1.75,18000,Scheduled, present
```

---

## Module 2: Runway Command

A departure control system that uses an array-based Max-Heap so the highest-priority flight is always next for takeoff.

### Features
- Register a flight and reject duplicate Flight IDs.
- View the next flight to depart without removing it.
- Clear the highest-priority flight for takeoff.
- Declare an emergency for a flight.
- Report a flight delay.
- Display the departure board in priority order.
- Save to and load from `priority_flights.txt`.
- Calculate flight priority using the following formula:

**Priority Score = Base Score + Delay Minutes**

- Emergency: 300
- Delayed: 200
- Scheduled: 100

### How to Run
1. Open `DSA Project - FMS - Module 2.cpp` in Visual Studio.
2. Build and run the program.
3. Use the menu to choose an option.

### File Format
One flight per line in `priority_flights.txt`:

```text
203,Islamabad,Lahore,SereneAir,10:15,11:15,1.00,12000,Delayed,20,220
204,Lahore,Skardu,PIA,11:00,12:15,1.25,24000,Scheduled,0,100
```

---

## Module 3: Airport Network and Route Finder

A flight route management system that uses a directed Graph represented through an adjacency list. Each edge represents a flight and stores its Flight ID.

The graph is built using the available flight records from the previous modules.

### Features
- Build an airport network using a directed adjacency list.
- Store Flight IDs with their corresponding edges.
- Maintain outgoing flights in ascending Flight ID order.
- Use Breadth-First Search (BFS) to find reachable airports and the route with the fewest flight legs.
- Use Depth-First Search (DFS) to find all possible routes between two airports.
- Limit routes to a maximum of 4 flight legs.
- Prevent airports from being repeated within the same route.
- Calculate the total fare of each possible route.
- Identify and display the lowest-fare route.
- Display the airports, Flight IDs, and total fare for each route.

### How to Run
1. Open the integrated FMS project containing Modules 1, 2, and 3 in Visual Studio.
2. Build and run the program.
3. Use the menu to access the airport network and route-finding options.
4. Select the source and destination airports to search for routes.

### Route-Finding Methods

**Breadth-First Search (BFS):** Finds the route with the fewest flight legs between two airports.

**Depth-First Search (DFS):** Explores all possible routes, following the maximum limit of 4 flight legs, and identifies the route with the lowest total fare.

---

## Project Summary

| Module | Data Structure | Main Purpose |
|---|---|---|
| Module 1 | Binary Search Tree (BST) | Flight Database |
| Module 2 | Max-Heap | Runway and Departure Management |
| Module 3 | Graph (Adjacency List) | Airport Network and Route Finder |

The Flight Management System combines these three modules to manage flight records, control departure priorities, and find routes between airports.
