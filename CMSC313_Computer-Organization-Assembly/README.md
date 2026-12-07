# CMSC 313: Computer Organization & Assembly Language, Fall 2023

x86-64 assembly (NASM, Linux system calls) and mixing assembly with C.

| Folder | Description |
|---|---|
| `projects/project1` | Reads a string and a split point from the user, then reverses the string around that point with manual buffer handling and syscalls |
| `projects/project4` | Assembly `main` that calls C helpers (`read`, `weave`, `count`, `display`, `freeArray`) and `malloc`: builds an array of messages and reverses or edits them interactively |
| `projects/projectParts` | Building blocks: ASCII→integer conversion and experiments |
| `projects/test` | Two snapshots of project 4 during development ("working, no reverse" and "near-working reverse") |
| `in-class activites` | Username/password setter with length validation |

**Build (Linux x86-64):** `nasm -f elf64 -g main.asm && gcc -no-pie main.o cFunctions.c -o main` (or `make` where a makefile is present).
