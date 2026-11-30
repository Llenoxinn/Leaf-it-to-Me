# CMSC 123 — Trees Long Exam Reviewer (Implementation + Application)

This folder is built specifically for **CMSC 123 Data Structures Long Exams**, matching the exact **two 50-point sections** used in class:

| Exam Section | Weight | What the Professor Tests | Golden Rule |
| :--- | :---: | :--- | :--- |
| **Part 1: Implementation** | **50 pts** | Writing or modifying the **internals** of a Tree / BST / AVL / Splay class under **twists & constraints** (e.g., *no duplicates without calling `search`*, *direct `~BST()` in $O(1)$ extra space without calling `remove`*, *maintaining extra pointers/fields like `parent`, `child`, `height`, or `subtreeSize`*, *parent-pointer `successor`*, *all 4 AVL rotations + delete*, *left-associative expression trees*). | You **DO** access `private` members (`root`, `left`, `right`, `parent`, `height`, `balance`, `size`), and you **MUST** obey every time/space/helper-ban constraint! |
| **Part 2: Application** | **50 pts** | Solving applied problems using **ONLY the public ADT operations** listed in the exam table (often combining `BST` / `AVL` with `Queue`, `Stack`, or `List`), plus **explaining time complexity in full** under different underlying implementations. | **NEVER** touch private internals (`root`, `Node*`, `left`/`right`). Treat every ADT as a black box and call **only** the allowed operations! |

---

## Standard CMSC 123 ADT Operations Table (Part 2 Reference)

Unless a prompt specifies otherwise, assume these black-box operations are available (all ADTs also have `getSize()` and `isEmpty()`):

| `BST` / `AVL` (Ordered Set ADT) | `Queue` | `Stack` | `List` |
| :--- | :--- | :--- | :--- |
| `insert(x)` | `enqueue(x)` | `push(x)` | `insert(x, pos)`, `push_front(x)`, `push_back(x)` |
| `remove(x)` | `dequeue()` | `pop()` | `erase(pos)`, `pop_front()`, `pop_back()` |
| `search(x)` -> `bool` | `front()`, `rear()` | `top()` | `getItem(pos)` |
| `minimum()`, `maximum()` | `getSize()`, `isEmpty()` | `getSize()`, `isEmpty()` | `getSize()`, `isEmpty()` |
| `successor(x)`, `predecessor(x)` *(when listed)* | | | |

---

## Complexity Comparison Cheat Sheet (Classic Part 2C Exam Question!)

Professors love asking: *"What is the time complexity of your ADT solution if the structure was implemented using (a) an Unsorted Linked List, (b) a Sorted Array/Vector, (c) an Unbalanced BST, (d) an AVL Tree, or (e) a Splay Tree? Explain in full."*

Let $n$ = number of stored keys, $h$ = tree height:

| Operation | Unsorted Linked List | Sorted Array / Vector | Unbalanced BST | AVL Tree | Splay Tree |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **`search(x)`** | $O(n)$ | $O(\log n)$ (binary search) | Avg $O(\log n)$ / **Worst $O(n)$** | **$O(\log n)$ worst** | $O(\log n)$ amortized / $O(n)$ worst |
| **`insert(x)`** | $O(1)$ *(or $O(n)$ if no-dups)* | $O(n)$ *(shifting)* | Avg $O(\log n)$ / **Worst $O(n)$** | **$O(\log n)$ worst** | $O(\log n)$ amortized |
| **`remove(x)`** | $O(n)$ | $O(n)$ *(shifting)* | Avg $O(\log n)$ / **Worst $O(n)$** | **$O(\log n)$ worst** | $O(\log n)$ amortized |
| **`minimum()` / `maximum()`** | $O(n)$ | $O(1)$ (`a[0]`, `a[n-1]`) | Avg $O(\log n)$ / **Worst $O(n)$** | **$O(\log n)$ worst** | $O(\log n)$ amortized |
| **`getItem(pos)`** *(List)* | $O(n)$ *(walk from head)* | $O(1)$ *(random access)* | — | — | — |
| **Main Weakness** | Linear search | $O(n)$ shift on insert/delete | **Sorted inserts** create skewed chain ($h = n - 1$) | Rotation overhead + `height`/`balance` metadata | Single worst-case op can still be $O(n)$ |

> **Exam Tip:** Whenever a Part 2C question asks *"Explain in full"*, explicitly state:
> 1. How many times **each ADT operation** is called in your loop,
> 2. What **each operation costs** under each underlying implementation (both average and worst case for Unbalanced BST!), and
> 3. The **resulting total Big-O** (e.g., $n$ calls $\times O(n)$ worst-case skewed BST = **$O(n^2)$**, vs. $n \times O(\log n)$ on AVL = **$O(n \log n)$**)!

---

## Part 1: Implementation Drills (Twists & Constraints)

| # | Problem & Professor Twist | Guide & Trace | C++ Code |
| :---: | :--- | :--- | :--- |
| 01 | **No-Duplicates BST Insert + $O(1)$-Space Direct Destructor** — single-pass `insert` banning `search()`, plus iterative `~BST()` via `parent` pointers in $O(1)$ extra space banning `remove()` and recursion! | [Guide](implementation/01-bst-no-dups-and-o1-space-destructor.md) | [Code](implementation/01-bst-no-dups-and-o1-space-destructor.cpp) |
| 02 | **Parent-Pointer `successor`, `ancestor`, `descendant` & Segfault-Free `remove`** — matches lecture quiz, MP 11, and the Remove MP destructor post-mortem | [Guide](implementation/02-bst-parent-successor-and-safe-remove.md) | [Code](implementation/02-bst-parent-successor-and-safe-remove.cpp) |
| 03 | **Augmented BST with `subtreeSize` ($O(h)$ `kthSmallest` & `rank`)** — maintaining an extra invariant field on every `insert` and `remove` (modeled on the exam's `mid`-pointer twist!) | [Guide](implementation/03-bst-augmented-subtree-size-kth.md) | [Code](implementation/03-bst-augmented-subtree-size-kth.cpp) |
| 04 | **Complete AVL Rotations & Delete (`avl.cpp` / MP 12 Style)** — all 4 rotations (`LL`, `RR`, `LR`, `RL`), bottom-up `remove`, and comparison-counted `search` | [Guide](implementation/04-avl-complete-rotations-and-delete.md) | [Code](implementation/04-avl-complete-rotations-and-delete.cpp) |
| 05 | **Left-Associative Expression Tree Builder & Evaluator (MP 10 Style)** — builds an expression tree from unparenthesized infix (`100/2/5/5/2*100`), outputs prefix, postfix, and exact value | [Guide](implementation/05-expression-tree-build-and-eval.md) | [Code](implementation/05-expression-tree-build-and-eval.cpp) |
| 06 | **Splay Tree (`access`, `split`, `join`, `insert`, `remove`)** — full implementation of lecture slides 415–491 with `zig`, `zig-zig`, and `zig-zag` | [Guide](implementation/06-splay-tree-access-split-join.md) | [Code](implementation/06-splay-tree-access-split-join.cpp) |

---

## Part 2: Application Drills (ADT-Only + Complexity Analysis)

| # | Problem & Allowed ADTs | Guide & Analysis | C++ Code |
| :---: | :--- | :--- | :--- |
| 01 | **Deduplicate, Sort & Range-Extract `[lo, hi]`** (`BST` + `Queue` ADTs) | [Guide](application/01-bst-dedup-sort-and-range-extract.md) | [Code](application/01-bst-dedup-sort-and-range-extract.cpp) |
| 02 | **Ordered Set Operations: `areEqualSets`, `intersection`, `setDifference`** (`BST` ADT only, non-destructive!) | [Guide](application/02-bst-set-operations-adt.md) | [Code](application/02-bst-set-operations-adt.cpp) |
| 03 | **Binary Tree Level Stats & Zigzag Order** (`BinaryTree` + `Queue` + `Stack` ADTs) | [Guide](application/03-tree-level-stats-and-zigzag-adt.md) | [Code](application/03-tree-level-stats-and-zigzag-adt.cpp) |
| 04 | **Closest Value, Floor & Ceiling Queries** (`BST` + `Queue` ADTs) | [Guide](application/04-bst-floor-ceil-and-closest-stream-adt.md) | [Code](application/04-bst-floor-ceil-and-closest-stream-adt.cpp) |
| 05 | **Balanced Braces, Infix-to-Postfix & Expression Evaluator** (`Stack` + `Queue` ADTs) | [Guide](application/05-balanced-expr-and-postfix-eval-adt.md) | [Code](application/05-balanced-expr-and-postfix-eval-adt.cpp) |
| 06 | **Exam 2C Complexity Showdown** (`kSmallestUnique` analyzed across Unsorted List, Sorted Array, Unbalanced BST, AVL, and Splay) | [Guide](application/06-complexity-comparison-showdown.md) | [Code](application/06-complexity-comparison-showdown.cpp) |

---

## Full 100-Point Mock Long Exam

Practice under timed exam conditions (90–120 minutes) before peeking at the answer key:
- **Question Sheet (50 pts Implementation + 50 pts Application):** [trees-long-exam.md](mock-exam/trees-long-exam.md)
- **Full Answer Key, Traces & Grading Breakdown:** [trees-long-exam-solutions.md](mock-exam/trees-long-exam-solutions.md)

---

## Compiling & Running Any File

```powershell
g++ -std=c++17 -Wall -Wextra cmsc123/implementation/01-bst-no-dups-and-o1-space-destructor.cpp -o test.exe
.\test.exe
```
