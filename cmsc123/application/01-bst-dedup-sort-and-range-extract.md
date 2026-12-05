# Part 2 — 01. Deduplicate, Sort & Range-Extract `[lo, hi]` (BST + Queue ADTs)

- **Exam Style:** Part 2 — Application (strictly public ADT operations ONLY — NO `Node*` access!)
- **Allowed ADTs:**
  - `BST`: `insert(x)`, `remove(x)`, `search(x)`, `minimum()`, `maximum()`, `isEmpty()`, `getSize()`
  - `Queue`: `enqueue(x)`, `dequeue()`, `front()`, `isEmpty()`, `getSize()`

---

## Problem Statement

Given an unsorted `Queue` `q` of integers (possibly containing duplicates) and bounds `lo, hi`:
1. **`void dedupSortQueue(Queue &q)`**: Modify `q` so it contains only the **unique** integers in **strictly ascending order**.
2. **`void extractInRange(BST &tree, int lo, int hi, Queue &result)`**: Populate `result` with all keys in `tree` satisfying `lo <= x <= hi` in ascending order, **without modifying `tree`** (restore every removed key back!).

---

## ADT-Only Solution Blueprint

### 1. `dedupSortQueue(Queue &q)`
1. Drain `q` into a `BST` `t`: while `!q.isEmpty()`, pop `x = q.front(); q.dequeue();` and `if (!t.search(x)) t.insert(x);`.
2. Drain `t` in ascending order using `minimum()` + `remove()`:
   - While `!t.isEmpty()`: `m = t.minimum(); t.remove(m); q.enqueue(m);`.

### 2. `extractInRange(BST &tree, int lo, int hi, Queue &result)` (Non-Destructive!)
- Drain all keys from `tree` via `minimum()` + `remove()` into a backup `Queue backup` (and enqueue into `result` if `lo <= m && m <= hi`).
- Restore `tree` by re-inserting all elements from `backup`! *(Exam note: inserting in sorted order into an **unbalanced** BST makes it skewed, whereas an **AVL** stays balanced!)*

---

## Complexity Comparison (Exam 2C Style)
Let $n$ = number of elements:
- **Unbalanced BST:** Average $O(n \log n)$, **Worst Case $O(n^2)$** (if `q` is already sorted or reverse-sorted!).
- **AVL Tree:** **$O(n \log n)$ worst case** (every `insert`, `minimum`, `remove` is $O(\log n)$).
- **Space:** $O(n)$ for the auxiliary `BST` / `Queue`.

---

## Implementation
- **C++ Solution:** [01-bst-dedup-sort-and-range-extract.cpp](01-bst-dedup-sort-and-range-extract.cpp)
