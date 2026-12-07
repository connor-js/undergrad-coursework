# CMSC 202: Computer Science II (C++), Spring 2023

## Projects
| Project | Description | Concepts |
|---|---|---|
| `proj1` | Weather-balloon hunt: guess the balloon's (x, y) location on a map with distance hints (plus an extra-credit version) | 2-D arrays, functions, random numbers |
| `proj2` | **PotionCraft:** gather ingredients and craft potions through a shop interface; loads recipes from a data file | Classes, structs, file I/O |
| `proj3` | **DNA Transcription & Translation:** loads DNA strands into linked lists, transcribes to mRNA and translates codons to amino acids | Singly linked lists, dynamic memory |
| `proj4` / `proj4Ext` | **Bloons-style tower defense:** monkeys (Dart, Boomerang, Bomb) pop bloons of increasing strength (Ext adds Lead and Zebra bloons) | Abstract classes, inheritance, polymorphism |
| `proj5` | Word-frequency bar chart: reads a text, removes common words and prints a sorted histogram using a templated linked list (`proj5 hand in/` is the submitted version) | Templates, linked lists, sorting |

## Labs
`lab0`–`lab13`: printing and I/O, functions, arrays and C-strings, pass-by-reference/pointers, vectors and enums,
linked lists (TaskManager), debugging with GDB, inheritance (Doctor/Patient NPCs), polymorphism (Art/Movie/Painting),
templates, Rule of Three (Pancakes), recursion.

**Build:** most folders have a `makefile`, so run `make` then `make run` (g++, C++11). Single-file labs: `g++ -Wall labN.cpp -o labN`.

**Instructor-provided:** lab skeletons/headers in `labs/lab3`, `lab8` (Danielle Dishop), `lab10` (Tyler Castle), `lab11`/`lab00`;
`projects/proj2/Shop.h` and the `proj5/proj5.cpp` driver (Jeremy Dixon); project data/sample files (`*_data*.txt`, `*_sample*.txt`).
