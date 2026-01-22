# Rideshare Simulation

**C++ Event-Driven Rideshare System**  

A simulation of a rideshare platform modeling drivers and riders using **event-driven programming** and **priority queues**. Designed to track ride assignments, wait times, and overall system performance.

---

## Key Features

- **Event-Driven Dispatch:** Processes rider requests and ride completions chronologically using a priority queue.  
- **Driver-Rider Matching:** Assigns nearest available drivers and tracks wait times, ride completions, and timeouts.  
- **Modular OOP Design:** `Driver`, `Rider`, `Event`, and `Dispatch` classes enable scalable and maintainable code.  
- **Performance Metrics:** Collects and reports key metrics for analysis and optimization.

---

## Tech Stack

- C++17, STL (priority_queue, vector)  
- Object-Oriented Programming  
- Event-Driven Simulation  

---

## Build & Run

```bash
g++ -std=c++17 src/*.cpp -Iinclude -o simulator
./simulator

---

How It Works

Riders request rides at specific times with maximum wait constraints.

The system assigns available drivers to riders based on proximity.

Driver and rider states are updated as rides are completed or timed out.

Key metrics are collected to evaluate system performance.

---

Example output:

Simulation Results:
Total Riders: 3
Completed Rides: 3
Timed Out Riders: 0
Average Wait Time: 1.33