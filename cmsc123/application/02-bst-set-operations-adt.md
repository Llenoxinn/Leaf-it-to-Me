# Part 2 — 02. Ordered Set Operations Using Only BST ADT

- **Exam Style:** Part 2 — Application (non-destructive ADT-only set operations!)
- **Allowed ADTs:** `BST` (`insert`, `remove`, `search`, `minimum`, `isEmpty`, `getSize`) + `Queue` (`enqueue`, `dequeue`, `front`, `isEmpty`).

---

## Problem Statement

Using **only** public ADT operations and **leaving both input BSTs completely restored**:
1. `bool areEqualSets(BST &a, BST &b)` — returns `true` iff `a` and `b` contain the exact same set of keys (even if their internal tree shapes differ!).
2. `BST intersection(BST &a, BST &b)` — returns a new BST of keys present in **both** `a` and `b`.
3. `BST setDifference(BST &a, BST &b)` — returns a new BST of keys in `a` that are **not** in `b`.

---

## Why This Is a Classic Exam Question
- Two BSTs built from `[20, 10, 30]` and `[10, 20, 30]` have **different tree structures**, yet represent the **exact same mathematical set**!
- Using ADT operations (`minimum()` + `remove()` + restore via `Queue`), we stream each BST in sorted order cleanly without ever touching `Node*`!
- **Shortcut for `areEqualSets(a, b)`:** If `a.getSize() != b.getSize()`, return `false` in $O(1)$! Otherwise drain `a` via `minimum()`/`remove()`, test `b.search(x)` for every `x`, and restore `a`!

---

## Complexity (Let $|a| = n$, $|b| = m$)
- **AVL Tree:** $O(n \log n + n \log m)$ worst case.
- **Unbalanced BST:** Average $O(n \log n + n \log m)$, **Worst Case $O(n^2 + n m)$** if either tree is skewed!

---

## Implementation
- **C++ Solution:** [02-bst-set-operations-adt.cpp](02-bst-set-operations-adt.cpp)
