# Part 1 — 04. Complete AVL Rotations, Search Probe Count & Delete (`avl.cpp` / MP 12 Style)

- **Exam Style:** Part 1 — Implementation (directly completes the professor's unfinished `avl.cpp` + **MP 12** + lecture `delete 80` rotation trace!)
- **Twists & Constraints:**
  1. Complete all 4 rotations (`leftrotate`, `rightrotate`, `leftrightrotate`, `rightleftrotate`) keeping `parent`, `child` (`-1` left, `1` right, `0` root), `height`, and `balance` consistent!
  2. `int searchProbes(int x, bool &found)` counts exact node comparisons (matching MP 12's `3 FOUND` / `3 !FOUND` behavior).
  3. `bool remove(int x)` performs BST 3-case deletion and **rebalances all the way up to `root`** (unlike `insert`, `remove` may trigger multiple rotations on the path back to root!).

---

## Key Exam Traps in `avl.cpp`
1. **Missing `r->child = n->child` in `leftrotate`:** When `r` replaces `n`, `r` inherits `n`'s side (`-1` or `+1`) under parent `p`, while `n` becomes `r`'s left child (`n->child = -1`)!
2. **Updating height of `n` BEFORE `r`:** `n` is now the child of `r`, so `n->height` MUST be recomputed first before computing `r->height`!
3. **AVL delete tie-break (`child->balance == 0`):** During deletion, if `curr` becomes left-heavy (`lh - rh == 2`) and `curr->left` has `balance == 0` (equal left/right subtrees!), a **SINGLE right rotation** suffices (do NOT double-rotate!).

---

## Implementation
- **C++ Solution:** [04-avl-complete-rotations-and-delete.cpp](04-avl-complete-rotations-and-delete.cpp)
