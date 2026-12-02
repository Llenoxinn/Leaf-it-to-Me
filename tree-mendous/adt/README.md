# Tree-mendous Black-Box BST ADT Suite (`adt/`)

This subfolder demonstrates **strict Black-Box Abstract Data Type (ADT) separation** — the exact principle tested in CMSC 123 Part 2 Application exams: solution code (`template <typename BST>`) may call **only** the public ordered-BST contract without ever touching private arrays, index pools, heights, or balance factors.

Every problem compiles once against [`tree_adt.hpp`](tree_adt.hpp) and executes **all unit tests and sorted adversarial stress tests identically** on two swappable backing structures:
1. **`ArrayBST`** — Iterative unbalanced BST backed by fixed parallel raw arrays (`keys[]`, `leftChild[]`, `rightChild[]`, `freeStack[]` up to `ADT_MAX_NODES = 2048`).
2. **`BalancedAVL`** — Recursive self-balancing AVL tree backed by a dynamic `vector<AVLNode>` index pool + free-list recycling (`LL`/`RR`/`LR`/`RL` rotations on insert and delete).

*(Note: Zero `std::set` / `std::map` is used anywhere in `tree_adt.hpp` or any problem solution.)*

---

## Standard Public BST ADT Contract (`tree_adt.hpp`)

| Operation | Signature | Semantics | `ArrayBST` (Avg / Worst) | `BalancedAVL` (Worst) |
| :--- | :--- | :--- | :---: | :---: |
| **`insert`** | `void insert(int x)` | Insert unique integer `x` (ignores duplicates) | $O(\log n)$ / $O(n)$ | **$O(\log n)$** |
| **`remove`** | `bool remove(int x)` | Remove `x` if present (returns whether found) | $O(\log n)$ / $O(n)$ | **$O(\log n)$** |
| **`search`** | `bool search(int x)` | Return `true` iff `x` exists in BST | $O(\log n)$ / $O(n)$ | **$O(\log n)$** |
| **`getMin`** | `int getMin()` | Return smallest stored key (requires `!isEmpty()`) | $O(\log n)$ / $O(n)$ | **$O(\log n)$** |
| **`getMax`** | `int getMax()` | Return largest stored key (requires `!isEmpty()`) | $O(\log n)$ / $O(n)$ | **$O(\log n)$** |
| **`getFloor`** | `bool getFloor(int x, int &out)` | Largest key $\le x$; sets `out`, returns `false` if none | $O(\log n)$ / $O(n)$ | **$O(\log n)$** |
| **`getCeil`** | `bool getCeil(int x, int &out)` | Smallest key $\ge x$; sets `out`, returns `false` if none | $O(\log n)$ / $O(n)$ | **$O(\log n)$** |
| **`getSize`** | `int getSize()` | Number of unique keys currently stored | $O(1)$ | **$O(1)$** |
| **`isEmpty`** | `bool isEmpty()` | Return `true` iff `getSize() == 0` | $O(1)$ | **$O(1)$** |

---

## Curated Black-Box ADT Problem Index (8 Problems)

| # | Problem | Difficulty | ADT Methods Used | Guide | C++ Consumer |
| :---: | :--- | :---: | :--- | :--- | :--- |
| 01 | Range Sum of BST (LC #938) | Easy | `insert`, `remove`, `getMin`, `getSize`, `isEmpty` | [Guide](01-range-sum-of-bst/01-range-sum-of-bst.md) | [Code](01-range-sum-of-bst/01-range-sum-of-bst.cpp) |
| 02 | Minimum Absolute Difference in BST (LC #530) | Easy | `insert`, `remove`, `getMin`, `getSize`, `isEmpty` | [Guide](02-minimum-absolute-difference-in-bst/02-minimum-absolute-difference-in-bst.md) | [Code](02-minimum-absolute-difference-in-bst/02-minimum-absolute-difference-in-bst.cpp) |
| 03 | Two Sum IV - Input is a BST (LC #653) | Easy | `insert`, `remove`, `getMin`, `getMax`, `getSize`, `isEmpty` | [Guide](03-two-sum-iv-input-is-a-bst/03-two-sum-iv-input-is-a-bst.md) | [Code](03-two-sum-iv-input-is-a-bst/03-two-sum-iv-input-is-a-bst.cpp) |
| 04 | Kth Smallest Element in a BST (LC #230) *(Solved: `Acetylsphae`)* | Medium | `insert`, `remove`, `getMin`, `getSize`, `isEmpty` | [Guide](04-kth-smallest-element-in-a-bst/04-kth-smallest-element-in-a-bst.md) | [Code](04-kth-smallest-element-in-a-bst/04-kth-smallest-element-in-a-bst.cpp) |
| 05 | Binary Search Tree Iterator (LC #173) | Medium | `insert`, `remove`, `getMin`, `isEmpty`, `getSize` | [Guide](05-binary-search-tree-iterator/05-binary-search-tree-iterator.md) | [Code](05-binary-search-tree-iterator/05-binary-search-tree-iterator.cpp) |
| 06 | Closest Nodes Queries in a BST (LC #2476) | Medium | `insert`, `getFloor`, `getCeil` | [Guide](06-closest-nodes-queries-in-a-bst/06-closest-nodes-queries-in-a-bst.md) | [Code](06-closest-nodes-queries-in-a-bst/06-closest-nodes-queries-in-a-bst.cpp) |
| 07 | Contains Duplicate III (LC #220) | Hard | `insert`, `remove`, `getCeil`, `getSize` | [Guide](07-contains-duplicate-iii/07-contains-duplicate-iii.md) | [Code](07-contains-duplicate-iii/07-contains-duplicate-iii.cpp) |
| 08 | Data Stream as Disjoint Intervals (LC #352) | Hard | `insert`, `remove`, `getMin`, `isEmpty`, `getSize` | [Guide](08-data-stream-as-disjoint-intervals/08-data-stream-as-disjoint-intervals.md) | [Code](08-data-stream-as-disjoint-intervals/08-data-stream-as-disjoint-intervals.cpp) |

---

## Compile & Run Any ADT Problem

```powershell
g++ -std=c++17 -Wall -Wextra -Werror tree-mendous/adt/07-contains-duplicate-iii/07-contains-duplicate-iii.cpp -o test.exe
.\test.exe
```

---

## Related Sections

- **Playbook Root:** [`tree-mendous/`](../README.md)
- **CMSC 123 Part 2 Exam Drills:** [`cmsc123/`](../../cmsc123/README.md)
