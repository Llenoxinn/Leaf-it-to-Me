# 07. Binary Tree Right Side View (LeetCode #199)

- **Difficulty:** Medium
- **Pattern:** Level-Order BFS Last-Node / Right-First DFS
- **Reference:** [LeetCode 199 — Binary Tree Right Side View](https://leetcode.com/problems/binary-tree-right-side-view/)

---

## Problem Statement

Imagine standing on the **right side** of a binary tree. Return the values of the nodes you can see ordered from **top to bottom** (the rightmost node at every depth!).

### Example
```text
        1         <-- 1
       / \
      2   3       <-- 3
       \   \
        5   4     <-- 4
       /
      7           <-- 7  (visible from the right even though it's in the left subtree!)
Output: [1, 3, 4, 7]
```

---

## How to Approach This Problem

### Two Equally Clean $O(n)$ Approaches
1. **BFS Level-Order:** At each level of size `levelSize`, the node at `i == levelSize - 1` is the **rightmost node** of that depth!
2. **Right-First Preorder DFS (`Root -> Right -> Left`):** Track `depth`. The **first** node ever visited at a new `depth == (int)view.size()` is guaranteed to be the rightmost node at that depth!

> **Common Pitfall:** Just walking `curr = curr->right` misses node `7` above when the left subtree is deeper than the right subtree!

---

## Complexity
- **Time:** $O(n)$ — visits every node once.
- **Space:** $O(h)$ for DFS or $O(w)$ for BFS.

---

## Implementation
- **C++ Solution:** [07-binary-tree-right-side-view.cpp](07-binary-tree-right-side-view.cpp)
