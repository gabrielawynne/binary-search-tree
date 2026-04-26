# Binary Search Tree

An unbalanced BST implementation in C. Supports insertion, search, rank-based selection, and tree verification. Each node stores its subtree size (rank), which makes order-statistic operations (`select` and `invSelect`) efficient without needing a full traversal.

## Files

- `bst.h` — struct definition and function declarations
- `bst.c` — implementation
- `driver.c` — reads operations from stdin and runs them against the tree

## Build

```bash
gcc -o bst driver.c bst.c -std=c99 -Wall
```

## Run

The driver reads operations from stdin. You can pipe in a data file:

```bash
./bst < bst.a.dat
```

Or type operations interactively (enter `0` to quit).

## Operations

Each line in the input is an operation number followed by any needed argument:

| Op | Argument | What it does |
|----|----------|--------------|
| `1 <key>` | int | Insert key (skips duplicates) |
| `2 <key>` | int | Print the rank of a key |
| `3 <rank>` | int | Print the key at a given rank |
| `4` | — | Print the full tree structure |
| `5` | — | Verify BST invariants and node sizes |
| `0` | — | Exit |

Example input:
```
1 40
1 20
1 60
1 10
2 20
3 2
4
5
0
```

## Notes

- Keys are integers only (defined in `bst.h` as `typedef int Key`)
- Duplicate inserts are silently ignored
- `STverifyProperties()` checks both the BST ordering invariant and that each node's stored rank matches its actual subtree count — it exits with an error message if anything's wrong
