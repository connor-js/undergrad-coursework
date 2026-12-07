# CMSC 341: Data Structures (C++), Fall 2023

| Project | Data structure | Description |
|---|---|---|
| `project-0` | 2-D dynamic arrays | Bingo card generator and game simulation |
| `project-1` | Compressed Sparse Row (CSR) matrix | Sparse-matrix class with dynamic arrays, deep copy and assignment |
| `project-2` | AVL tree | **Satellite network** (`SatNet`) storing satellites by ID, with rebalancing, removal of deorbited satellites and range counts |
| `project-3` | Skew and leftist heaps | **Patient priority queue** that switches between skew/leftist and min/max heaps at runtime (rebuilds on change) |
| `project-4` | Hash table | **Car dealership database** with quadratic and double-hash probing and incremental rehashing |
| `project3.5` | | Rework of project 3 |
| `homeworks/hw1` | | C++ warm-up questions |

Each project has `mytest.cpp`, my own test suite of normal, edge and error cases plus timing tests.

**Build:** `make` then `make run` (or `make val` to run under Valgrind).

**Instructor-provided:** the headers' public interfaces (`*.h`), the `driver.cpp` sample programs and `driver.txt` outputs.
The `.cpp` implementations and `mytest.cpp` files are mine.
