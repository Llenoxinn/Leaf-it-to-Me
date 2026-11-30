# 03. Recover Binary Search Tree (LeetCode #99)

- **Difficulty:** Hard
- **Pattern:** Inorder Inversion Pair Detection (Adjacent vs. Non-Adjacent Swap)
- **Reference:** [LeetCode 99 — Recover Binary Search Tree](https://leetcode.com/problems/recover-binary-search-tree/)

---

## Problem Statement

Two nodes of a Binary Search Tree were **swapped by mistake**. Recover the BST in-place without changing its structure.

### Examples
```text
Case 1 (Non-adjacent swap): Inorder [1, 6, 3, 4, 5, 2, 7]
   Inversions: (6 > 3) and (5 > 2)  -> swap first=6 with second=2!

Case 2 (Adjacent swap):     Inorder [1, 3, 2, 4]
   Inversion:  (3 > 2) ONLY         -> swap first=3 with second=2!
```

---

## How to Approach This Problem

During an **Inorder traversal**, track `prev`, `first`, and `second`:
- Whenever `prev != NULL && prev->val > curr->val` (an **inversion**!):
  - If `first == NULL`: set `first = prev` (only captured on the **1st** inversion!).
  - **Always** update `second = curr` (if a 2nd inversion occurs later, `second` overwrites cleanly; if not, adjacent swap already has `second = curr`!).
- After traversal finishes, swap `first->val` and `second->val`!

---

## Complexity
- **Time:** $O(n)$ — single inorder traversal.
- **Space:** $O(h)$ recursion stack (or $O(1)$ using Morris threaded inorder).

---

## Implementation
- **C++ Solution:** [03-recover-binary-search-tree.cpp](03-recover-binary-search-tree.cpp)
