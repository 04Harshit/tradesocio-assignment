# High-Performance Order Matching & Position Management Engine

An in-memory order book execution pipeline and portfolio tracking engine written in C++17. This project implements deterministic matching logic alongside a weighted-average cost position tracking matrix.

---

## Project Structural Component Maps

The engine code completely segregates interface declarations from structural execution routines across standalone compilation files (fully free of custom `.hpp` structures):
* **`src/Types.h`**: Houses raw underlying structures (`Order`, `Fill`, `Side`).
* **`src/OrderBook.h` & `src/OrderBook.cpp`**: Implements Task 1 (Order Matching Engine).
* **`src/PnLEngine.h` & `src/PnLEngine.cpp`**: Implements Task 2 (Position & PnL Engine).
* **`main.cpp`**: Serves as the central driver program, orchestration dashboard, and automated testing suite.

---

## Architectural Core Design Decisions

### Task 1: Order Matching Engine (OME) Commands
The order book utilizes specialized `std::map` collections to separate liquidity sides, managing priority chains cleanly:
* **`NEW`**: Matches incoming aggressive liquidity against opposing resting limit tiers ($O(1)$ lookup for top-of-book layers). Bids sort descending via `std::greater`, while Asks sort ascending via `std::less`.
* **`CANCEL`**: Erases a targeted identifier from its respective price layer list in $O(1)$ lookup time using an internal `std::unordered_map` tracker.
* **`MODIFY`**: Follows strict time-priority exchange matching conventions:
  * Decreasing or maintaining quantity preserves the order's existing location in the execution queue.
  * Increasing quantity or altering price strips the priority window, forcing the order to lose priority and register at the back of the queue.
* **`PRINT`**: Outputs an ASCII snapshot of active book depth and volume aggregates per layer.

### Task 2: Position & PnL Engine Commands
Manages dynamic ledger balance configurations upon trade verification:
* **`FILL`**: Implements the **Weighted Average Cost (WAC)** tracking convention. Realized profits or losses are instantly locked in upon position scale-downs or flat conversions, while average open-cost pricing alters dynamically when adding to an open position exposure.
* **`PRICE`**: Performs mark-to-market valuations by updating the underlying ticker pricing structure to dynamically update unrealized paper PnL.
* **`PRINT`**: Displays net position inventory, average open execution price, total realized performance, and total unrealized performance metrics.

---

## Verification Testing Philosophy

To keep the coding assignment self-contained and straight-forward, **all automated unit tests, validation assertions, and system simulations are embedded directly within `main.cpp`**. 

Running the driver program will execute a sequence of validation scripts checking:
1. Multi-tier order crossing and correct matching logic.
2. Price-time layer priority sequencing.
3. Queue demotion triggers during specific modification events.
4. Mathematical validation of average open execution costs and realized/unrealized PnL figures.

---

## Compilation and Execution

Compile the unified source dependencies using any standard C++17 compliant toolchain:

```bash
# Compile via GCC Compiler linking local compilation units
g++ -std=c++17 main.cpp src/OrderBook.cpp src/PnLEngine.cpp -Isrc -o tradingEngine.out

# Run verification suite and simulation
./tradingEngine