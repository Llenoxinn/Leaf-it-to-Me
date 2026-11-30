# Part 2 — 04. Closest Value, Floor & Ceiling Queries (BST ADT)

- **Exam Style:** Part 2 — Application (strictly public ADT operations — using `insert`, `remove`, `search`, `successor`, `predecessor`!)
- **Allowed ADTs:** `BST` (`insert`, `remove`, `search`, `hasSuccessor`, `successor`, `hasPredecessor`, `predecessor`, `isEmpty`).

---

## Problem Statement

Given a non-empty `BST` ADT `tree` and a query integer `target`, implement **without mutating `tree`**:
1. **`int findClosest(BST &tree, int target)`**: Return the key in `tree` with minimum `|key - target|` (break ties by returning the smaller key).
2. **`bool findFloor(BST &tree, int target, int &out)`**: Largest key `<= target`.
3. **`bool findCeil(BST &tree, int target, int &out)`**: Smallest key `>= target`.

---

## The Clean ADT Trick: Temporary Probe Insert!
When `BST` exposes `search`, `insert`, `remove`, `predecessor`, and `successor`:
1. If `tree.search(target)` is `true` $\rightarrow$ `target` itself IS the exact floor, ceil, and closest value in **$O(h)$**!
2. Otherwise:
   - Temporarily call `tree.insert(target)`.
   - Now `predecessor(target)` IS the exact **floor**, and `successor(target)` IS the exact **ceiling**!
   - Compare `|target - floor|` vs `|ceil - target|` to pick the closer one.
   - **Immediately call `tree.remove(target)`** so `tree` is completely unchanged!

---

## Complexity
- **AVL Tree:** **$O(\log n)$ worst case** (only 1 `search`, 1 `insert`, 2 neighbor queries, 1 `remove` — never drains the tree!).
- **Unbalanced BST:** Average $O(\log n)$, **Worst Case $O(n)$** if skewed!

---

## Implementation
- **C++ Solution:** [04-bst-floor-ceil-and-closest-stream-adt.cpp](04-bst-floor-ceil-and-closest-stream-adt.cpp)
