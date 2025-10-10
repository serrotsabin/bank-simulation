# HW3 Bank Simulation

---------------------------------------------------------------------------------------------------

Description:
This program simulates a bank with multiple tellers and an optional express window.
Customers arrive randomly over a given simulation time and require a random amount of service time.
The simulation keeps track of:
    • Total number of customers served
    • Average and maximum waiting time
    • Percentage of time there is a line (both main and express)
It demonstrates queue-based discrete event simulation.

---------------------------------------------------------------------------------------------------

How It Works:
1. Each minute, 0–4 new customers arrive based on probability.
2. Each customer is assigned a random service time (1–6 minutes).
3. Express customers (service time = 1) may go to an express window if available.
4. Tellers and the express window serve customers in a first-come, first-served manner.
5. The simulation tracks performance metrics for the entire run.

---------------------------------------------------------------------------------------------------

## Files
- `main.cpp` : entry point

## How to Compile

### Option 1: Using Makefile (recommended)
- On Linux/macOS:
  ```bash
  make
  ./main

- On Windows:
  mingw32-make
  main.exe

### Option 2: Manual Compilation
- On Linux/macOS:
  g++ -std=c++17 main.cpp -o main
  ./main

- On Windows:
  g++ -std=c++17 main.cpp -o main.exe
  main.exe

