# GeoX v1.0 — Mini Google Maps Backend Engine

## What It Does
GeoX simulates the backend of a mapping application (inspired by Google Maps) using **8 advanced data structures** from DS-II, showing measured performance improvements over the algorithms early mapping systems used.

## How To Build & Run (MSYS2 MinGW64)

Open **MSYS2 MinGW64** terminal:
```bash
cd "d:/SY B.Tech/SEM 4/DS CP/GeoX"
g++ -std=c++17 -O2 -o geox.exe main.cpp utils/DataGenerator.cpp core/Trie.cpp core/SuffixArray.cpp core/KDTree.cpp core/Quadtree.cpp core/SegmentTree.cpp core/FibonacciHeap.cpp core/BinaryHeap.cpp core/AVLTree.cpp core/SkipList.cpp core/UnionFind.cpp engine/Dispatcher.cpp engine/BenchmarkRunner.cpp
./geox.exe
```

Or with Makefile:
```bash
make
./geox.exe
```

## Menu
| Option | Scenario | Old Algorithm | New DS-II Algorithm |
|---|---|---|---|
| 1 | Autocomplete | Sorted Array | **Trie** (Unit 3) |
| 2 | Nearest POI | Linear Scan → Quadtree | **KD-Tree** (Unit 5) |
| 3 | Route Finding | Binary Heap | **Fibonacci Heap** (Unit 2) |
| 4 | POI Registry | Sorted Array | **AVL Tree** (Unit 1) |
| 5 | Road Range Query | Linear Scan | **Segment Tree** (Unit 5) |
| 6 | Address Matching | Brute Force | **Suffix Array** (Unit 3) |
| 7 | Full Benchmark | — | All 6 scenarios |
| 8 | Manual Console | — | SEARCH, NEAREST, ZONE, TOPK, STATS |
| 9 | Exit | — | — |

## Console Commands (Option 8)
| Command | Action | DS Used |
|---|---|---|
| `SEARCH <prefix>` | Autocomplete suggestions | Trie |
| `NEAREST <x> <y>` | Nearest POI to coordinates | KD-Tree |
| `ZONE <n1> <n2>` | Check if two road nodes are connected | Union-Find |
| `TOPK <k>` | Top-K nearest POIs | Skip List |
| `STATS` | Show all structure stats | All |
