# Leaf-It-To-Me

A comprehensive study repository for learning, implementing, and mastering **Tree** data structures and algorithms in **C++** — covering **Binary Trees**, **Tree Traversals & Expression Trees**, **Binary Search Trees (BST)**, **AVL Trees**, **Splay Trees**, a **40-problem LeetCode Binary Tree & BST Playbook** (with dual standard & zero-STL raw-array implementations plus an **8-problem Black-Box BST ADT Suite**), and a **CMSC 123 Long Exam Reviewer**.

## Overview

This repository organizes the entire **Tree ADT** curriculum into clean, standalone topic folders (with lecture-faithful primary implementations and extended `*-alt.cpp` alternatives), complete illustrated study notes with dry-run traces, LeetCode pattern practice, black-box ADT consumers (`ArrayBST` vs. `BalancedAVL`), and exam-style Implementation + Application drills.

### Repository Structure

```text
Leaf-It-To-Me/
├── README.md
├── treeNotes.md                               # Complete Tree ADT lecture notes, diagrams & traces
├── binary-we-meet-again/                      # Binary Tree (terminology, node class, search preliminaries)
├── pre-order-post-order-pour-me-another/      # Traversals (pre/in/post/level order, expression trees)
├── bst-friends-forever/                       # BST (search, min, max, insert, remove, height, successor)
├── avlanche/                                  # Self-balancing trees (AVL rotations/delete + Splay trees)
├── tree-mendous/                              # 40-problem LeetCode Playbook (14 Easy, 16 Med, 10 Hard) + adt/
│   ├── README.md                              # Pattern cheat sheet, 40-problem index & -solved tracker
│   ├── easy/                                  # 14 Easy problems (each with .md, .cpp, -array.cpp)
│   ├── medium/                                # 16 Medium problems (each with .md, .cpp, -array.cpp)
│   ├── hard/                                  # 10 Hard problems (each with .md, .cpp, -array.cpp)
│   └── adt/                                   # Black-Box BST ADT Suite (tree_adt.hpp + 8 problems)
└── cmsc123/                                   # CMSC 123 Long Exam Reviewer (Part 1, Part 2 & Mock Exam)
```

### Current Contents

- [`treeNotes.md`](treeNotes.md) — Complete, illustrated Tree ADT study notes covering tree terminology & height/depth formulas, Binary Tree `node` design, DFS/BFS traversals, Expression Trees, BST operations (including the classic `remove` + destructor segfault post-mortem), full step-by-step AVL insertion & deletion rotation traces (`LL`, `RR`, `LR`, `RL`), and Splay Tree `zig` / `zig-zig` / `zig-zag` traces.
- [`binary-we-meet-again/`](binary-we-meet-again/README.md) — **Binary Tree Foundations**: Terminology, full/complete/perfect properties, `binTree.cpp` (lecture-style `node` class with parent/child links and recursive traversal/search preliminaries).
- [`pre-order-post-order-pour-me-another/`](pre-order-post-order-pour-me-another/README.md) — **Traversals & Expression Trees**:
  - `traversals.cpp` — Recursive & iterative Preorder, Inorder, Postorder, and BFS Level-Order traversals.
  - `expression-tree.cpp` — Prefix/Infix/Postfix conversion and left-associative arithmetic Expression Tree builder & evaluator.
- [`bst-friends-forever/`](bst-friends-forever/README.md) — **Binary Search Trees (BST)**:
  - `bst.cpp` — Clean, lecture-faithful parent-linked BST (`search`, `minimum`, `maximum`, `insert`, `remove` with all 3 cases, `successor`, `predecessor`, `height`).
  - `bst-class-alt.cpp` — Alternative encapsulated OOP `BST` class with safe copy/destructor semantics and extended helpers.
- [`avlanche/`](avlanche/README.md) — **Self-Balancing Trees (AVL & Splay)**:
  - `avl.cpp` — Lecture / MP 12-style AVL Tree (`height`, `balance`, `LL`/`RR`/`LR`/`RL` rotations, probe-counted lookup).
  - `avl-with-delete-alt.cpp` — Alternative full AVL Tree supporting bottom-up rebalancing on both `insert` and `remove`.
  - `splay.cpp` — Self-adjusting **Splay Tree** (`zig`, `zig-zig`, `zig-zag`, `access`, `split`, `join`, `insert`, `remove`).
- [`tree-mendous/`](tree-mendous/README.md) — **DSA & LeetCode Binary Tree & BST Playbook**: **40 classic LeetCode problems** (**14 Easy, 16 Medium, 10 Hard**, flagging problems confirmed solved on `Acetylsphae` with `-solved` folders). Every problem ships with a full `.md` thinking blueprint & trace, a dual-solution index-arena `.cpp` (no `std::set`/`std::map`, no `const`/`static`/globals/`Node*`), and a pure zero-STL raw-array `-array.cpp`. Includes [`tree-mendous/adt/`](tree-mendous/adt/README.md) showcasing strict black-box ADT separation across `ArrayBST` and `BalancedAVL` (`adt/tree_adt.hpp`) over 8 curated problems.
- [`cmsc123/`](cmsc123/README.md) — **CMSC 123 Trees Long Exam Reviewer**: Modeled directly on the two 50-point CMSC 123 exam sections:
  - **Part 1 — Implementation (6 drills):** Twisted internal implementations under strict time/space/helper-ban constraints (`insertUnique` without `search()`, $O(1)$-space iterative `~BST()`, parent-pointer `successor`/`ancestor`/`descendant`, augmented `subtreeSize`, full AVL rotations & delete, MP 10 expression trees, and Splay `split`/`join`).
  - **Part 2 — Application (6 drills):** Pure black-box ADT-only solutions (`BST`, `AVL`, `Queue`, `Stack`, `List`) + full Exam 2C-style time complexity showdowns across Unsorted List, Sorted Array, Unbalanced BST, AVL, and Splay Trees.
  - **Full 100-Point Mock Long Exam:** Timed question sheet ([`trees-long-exam.md`](cmsc123/mock-exam/trees-long-exam.md)) and worked answer key with traces & grading rubric ([`trees-long-exam-solutions.md`](cmsc123/mock-exam/trees-long-exam-solutions.md)).

## Complexity Reference (Tree ADTs)

Let $n$ = number of nodes and $h$ = tree height ($\lfloor \log_2 n \rfloor \le h \le n - 1$).

| Operation | Binary Tree (Unordered) | Unbalanced BST (Avg / Worst) | AVL Tree (Worst) | Splay Tree (Amortized / Worst) |
| :--- | :---: | :---: | :---: | :---: |
| **Search (`search`)** | $O(n)$ | $O(\log n)$ / $O(n)$ | $O(\log n)$ | $O(\log n)$ / $O(n)$ |
| **Insert (`insert`)** | $O(1)$–$O(n)$ | $O(\log n)$ / $O(n)$ | $O(\log n)$ | $O(\log n)$ / $O(n)$ |
| **Delete (`remove`)** | $O(n)$ | $O(\log n)$ / $O(n)$ | $O(\log n)$ | $O(\log n)$ / $O(n)$ |
| **Min / Max** | $O(n)$ | $O(\log n)$ / $O(n)$ | $O(\log n)$ | $O(\log n)$ / $O(n)$ |
| **Traversals (DFS / BFS)** | $O(n)$ | $O(n)$ | $O(n)$ | $O(n)$ |
| **Space Complexity** | $O(n)$ | $O(n)$ | $O(n)$ | $O(n)$ |

> **Why AVL & Splay exist:** Inserting sorted keys (`1, 2, 3, ..., n`) into an **unbalanced BST** degenerates it into a linked list of height $h = n - 1$, degrading search/insert/remove to $O(n)$. **AVL Trees** maintain $|h(L) - h(R)| \le 1$ via rotations to guarantee $h = O(\log n)$ worst-case; **Splay Trees** amortize every operation to $O(\log n)$ without storing balance metadata.

## Build & Run

Every `.cpp` file in this repository is standalone and compiles cleanly with zero warnings under C++17 (`g++ -std=c++17 -Wall -Wextra -Werror`).

```bash
g++ -std=c++17 -Wall -Wextra -Werror bst-friends-forever/bst.cpp -o bst
./bst
```

On Windows (PowerShell):

```powershell
g++ -std=c++17 -Wall -Wextra -Werror bst-friends-forever/bst.cpp -o bst.exe
.\bst.exe
```

Try other core modules, playbook problems, and ADT consumers the same way:

```powershell
g++ -std=c++17 -Wall -Wextra -Werror binary-we-meet-again/binTree.cpp -o binTree.exe; .\binTree.exe
g++ -std=c++17 -Wall -Wextra -Werror avlanche/avl.cpp -o avl.exe; .\avl.exe
g++ -std=c++17 -Wall -Wextra -Werror tree-mendous/medium/16-balance-a-binary-search-tree/16-balance-a-binary-search-tree-array.cpp -o dsw.exe; .\dsw.exe
g++ -std=c++17 -Wall -Wextra -Werror tree-mendous/adt/07-contains-duplicate-iii/07-contains-duplicate-iii.cpp -o adt_dup3.exe; .\adt_dup3.exe
```

## Study Topics

- [x] Binary Tree terminology, height/depth math & node representation ([`treeNotes.md`](treeNotes.md), [`binary-we-meet-again/`](binary-we-meet-again/README.md))
- [x] Preorder, Inorder, Postorder (recursive & iterative), Level-Order BFS & Expression Trees ([`pre-order-post-order-pour-me-another/`](pre-order-post-order-pour-me-another/README.md))
- [x] BST `search`, `min`/`max`, `insert`, 3-case `remove`, `successor`/`predecessor` & destructor safety ([`bst-friends-forever/`](bst-friends-forever/README.md))
- [x] AVL balance factors, `LL`/`RR`/`LR`/`RL` rotations, AVL deletion & Splay Tree `zig`/`zig-zig`/`zig-zag` ([`avlanche/`](avlanche/README.md))
- [x] 40 DSA & LeetCode Binary Tree & BST Problems across Easy, Medium & Hard with raw-array twins ([`tree-mendous/`](tree-mendous/README.md))
- [x] 8 Black-Box BST ADT Problems comparing interchangeable `ArrayBST` and `BalancedAVL` ([`tree-mendous/adt/`](tree-mendous/adt/README.md))
- [x] CMSC 123 Exam Prep — Twisted Implementations, ADT-Only Applications & 100-pt Mock Exam ([`cmsc123/`](cmsc123/README.md))

## Related Repositories

Part of a connected **CMSC 123 Data Structures & Algorithms** study series — here is how the coursework Machine Problems and companion repositories connect directly to the modules in **Leaf-It-To-Me**:

| Repository | Topic | Direct Connections to Leaf-It-To-Me |
| :--- | :--- | :--- |
| [**Data-Structures-Machine-Problems**](https://github.com/Llenoxinn/Data-Structures-Machine-Problems) | Coursework MPs, Assignments & Reviewers | • [**MP 10: Expression Trees (`suchsymbols.cpp`)**](https://github.com/Llenoxinn/Data-Structures-Machine-Problems/tree/main/MP%2010) $\leftrightarrow$ [`pre-order-post-order-pour-me-another/`](pre-order-post-order-pour-me-another/README.md) & [`cmsc123/implementation/05`](cmsc123/implementation/05-expression-tree-build-and-eval.md)<br>• [**MP 11: Parent-Linked BST (`beMyMasterAncestor.cpp`)**](https://github.com/Llenoxinn/Data-Structures-Machine-Problems/tree/main/MP%2011) $\leftrightarrow$ [`bst-friends-forever/`](bst-friends-forever/README.md) & [`cmsc123/implementation/02`](cmsc123/implementation/02-bst-parent-successor-and-safe-remove.md)<br>• [**MP 12: Self-Balancing AVL Tree (`avlTree.cpp`)**](https://github.com/Llenoxinn/Data-Structures-Machine-Problems/tree/main/MP%2012) $\leftrightarrow$ [`avlanche/`](avlanche/README.md) & [`cmsc123/implementation/04`](cmsc123/implementation/04-avl-complete-rotations-and-delete.md)<br>• [**MP 13: Min-Heap Array Validator (`minHeapCheck.cpp`)**](https://github.com/Llenoxinn/Data-Structures-Machine-Problems/tree/main/MP%2013) $\leftrightarrow$ Complete Binary Tree array indexing in `treeNotes.md` & `Heap-Heap-Hooray` |
| [**HashbyHash**](https://github.com/Llenoxinn/HashbyHash) | Hashing & Hash Tables | Uses per-bucket **BSTs** for Separate Chaining (`hash.cpp`), directly building on [`bst-friends-forever/`](bst-friends-forever/README.md); shares the same [`hashuh/`](https://github.com/Llenoxinn/HashbyHash/tree/main/hashuh) playbook & [`cmsc123/`](https://github.com/Llenoxinn/HashbyHash/tree/main/cmsc123) exam reviewer structure |
| [**Heap-Heap-Hooray**](https://github.com/Llenoxinn/Heap-Heap-Hooray) | Binary Heaps & Priority Queues | Specializes **Complete Binary Trees** into array-backed Min/Max-Heaps (`heapNotes.md`), with companion [`heaps-dont-lie/`](https://github.com/Llenoxinn/Heap-Heap-Hooray/tree/main/heaps-dont-lie), [`heap-hop/`](https://github.com/Llenoxinn/Heap-Heap-Hooray/tree/main/heap-hop), and [`cmsc123/`](https://github.com/Llenoxinn/Heap-Heap-Hooray/tree/main/cmsc123) reviewers |
