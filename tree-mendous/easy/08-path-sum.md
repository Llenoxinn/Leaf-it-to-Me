# 08. Path Sum (LeetCode #112)

- **Difficulty:** Easy
- **Pattern:** Top-Down Preorder Remaining-Sum DFS
- **Reference:** [LeetCode 112 — Path Sum](https://leetcode.com/problems/path-sum/)

---

## Problem Statement

Given the `root` of a binary tree and an integer `targetSum`, return `true` if the tree has a **root-to-leaf** path whose node values sum to `targetSum`.

### Example
```text
        5
       / \
      4   8
     /   / \
    11  13  4
   /  \      \
  7    2      1
targetSum = 22 -> true (5 + 4 + 11 + 2 = 22)
```

---

## How to Approach This Problem

Pass the **remaining target** downward (`rem = targetSum - root->val`):
1. If `root == NULL`, return `false` (empty tree has NO root-to-leaf path, even when `targetSum == 0`!).
2. **Leaf check:** If `root->left == NULL && root->right == NULL`, return `root->val == targetSum`.
3. Otherwise recurse: `hasPathSum(root->left, rem) || hasPathSum(root->right, rem)`.

> **Common Pitfall:** Checking `if (root == NULL) return targetSum == 0;` is **WRONG**! On tree `1 -> left(2)` with `targetSum = 1`, `1`'s `right` child is `NULL` with remaining sum `0`, falsely returning `true` even though `1` is NOT a leaf!

---

## Complexity
- **Time:** $O(n)$ worst case.
- **Space:** $O(h)$ recursion stack.

---

## Implementation
- **C++ Solution:** [08-path-sum.cpp](08-path-sum.cpp)
