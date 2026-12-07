# CMSC 331: Principles of Programming Languages, Spring 2024

| Folder | Language | Description |
|---|---|---|
| `assign3` | flex + yacc (C) | Extended an interactive infix **calculator**: grammar, tokens, variables, assignment and extra operators (`assign3 copy` is an alternate version) |
| `assign4` | Scheme (Racket) | cons/list construction exercises and small recursive functions |
| `assign5` | Scheme | Recursive list functions: `shift-left`, `shift-right`, `zip`, `unzip`, `zipper`, with tests (`assign5test.ss`) |
| `assign6` | Prolog | Rules over a family fact base (`mother`, `sister`) and list predicates (`max`) |
| `scheme-practice` | Scheme | Counting items in nested lists; "additive factorial" |

**Run:** `cd assign3 && make && ./calc` · open `.rkt`/`.ss` files in DrRacket · `swipl assign6.pl`

**Instructor-provided:** the starting calculator grammar (based on zcalc by ruiz@capsl.udel.edu), the assignment stubs and the Prolog fact base.
Generated parser files (`lex.yy.c`, `y.tab.*`) are not committed; `make` regenerates them.
