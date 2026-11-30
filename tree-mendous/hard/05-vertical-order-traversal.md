# 05. Vertical Order Traversal of a Binary Tree (LeetCode #987)

- **Difficulty:** Hard
- **Pattern:** Coordinate `(col, row, val)` DFS + Lexicographical Grouping
- **Reference:** [LeetCode 987 — Vertical Order Traversal of a Binary Tree](https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/)

---

## Problem Statement

Assign the root coordinates `(row = 0, col = 0)`. For any node at `(r, c)`:
- Its left child is at `(r + 1, c - 1)`.
- Its right child is at `(r + 1, c + 1)`.

Return the **vertical order traversal**: columns ordered left-to-right; within each column, top-to-bottom (`row` ascending); if multiple nodes share the exact same `(row, col)`, sort them by **value ascending**.

### Example
```text
        1 (0,0)
       / \
  (1,-1)2   3(1,1)
     / \ / \
    4  6 5  7    <- 6 and 5 BOTH sit at (2, 0) -> tie-break: 5 before 6!
Output: [[4], [2], [1, 5, 6], [3], [7]]
```

---

## How to Approach This Problem

1. Collect a tuple `(col, row, val)` for every node via DFS (or BFS).
2. Sort all tuples lexicographically by `(col, row, val)` — C++ `tuple` or a small struct comparator handles all 3 tie-breaking rules automatically!
3. Group consecutive entries with the same `col` into column vectors.

---

## Complexity
- **Time:** $O(n \log n)$ for sorting the $n$ node coordinates.
- **Space:** $O(n)$ to store the coordinate list and output.

---

## Implementation
- **C++ Solution:** [05-vertical-order-traversal.cpp](05-vertical-order-traversal.cpp)
