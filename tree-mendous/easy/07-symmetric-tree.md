# 07. Symmetric Tree (LeetCode #101)

- **Difficulty:** Easy
- **Pattern:** Mirrored Dual-Subtree DFS
- **Reference:** [LeetCode 101 — Symmetric Tree](https://leetcode.com/problems/symmetric-tree/)

---

## Problem Statement

Given the `root` of a binary tree, check whether it is a **mirror of itself** (symmetric around its vertical center).

### Example
```text
Symmetric:        1             Not Symmetric:    1
                /   \                           /   \
               2     2                         2     2
              / \   / \                         \     \
             3   4 4   3                         3     3
```

---

## How to Approach This Problem

Write `isMirror(TreeNode *a, TreeNode *b)`:
1. Both `NULL` $\rightarrow$ `true`; only one `NULL` $\rightarrow$ `false`.
2. `a->val != b->val` $\rightarrow$ `false`.
3. Compare **outer pair** with **inner pair**:
   `isMirror(a->left, b->right) && isMirror(a->right, b->left)`.
4. Start with `isMirror(root->left, root->right)`.

---

## Complexity
- **Time:** $O(n)$ — visits each pair of nodes at most once.
- **Space:** $O(h)$ recursion stack.

---

## Implementation
- **C++ Solution:** [07-symmetric-tree.cpp](07-symmetric-tree.cpp)
