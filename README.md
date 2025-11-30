## Vehicle Simulation (MVC & Exceptions)

This repository contains my solution to HW3 from the **Advanced Topics in OOP** course.  
The assignment was to build a small **vehicle simulation** (trucks, choppers, state troopers, warehouses, etc.) using an MVC‑style architecture in C++.

### What this project does
- Simulates the state of a simple world with:
  - Different types of vehicles.
  - Warehouses and depots.
  - A 2D map and positions.
- Accepts commands to:
  - Create and control vehicles.
  - Advance simulation time.
  - Query or display the current state.
- Prints a text‑based view of the world and handles invalid commands with custom exceptions.

### Design highlights
- **Language**: C++
- **Key ideas**:
  - Clear separation between **Model**, **View**, and **Controller**.
  - A polymorphic `Vehicle` hierarchy (`Truck`, `Chopper`, `StateTrooper`, …).
  - A small geometry utility layer for working with locations and distances.
  - A `SimulationException` type for signalling simulation‑specific errors.
- **Main components**:
  - `Model` – owns and updates all simulation entities.
  - `View` – responsible for presenting the model (console view).
  - `Controller` – parses commands and coordinates between model and view.
  - `main.cpp` – sets things up and hands control to the controller.

### How to build & run
From this directory:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o vehicle_sim
./vehicle_sim IO-Tests/input
```

You can point the executable at the provided files under `IO-Tests/` or your own command input to experiment with different scenarios.
