# 06. Maximum Sum BST in Binary Tree (LeetCode #1373)

- **Difficulty:** Hard
- **Pattern:** Bottom-Up Postorder 4-Tuple Subtree Summary (`isBST, minVal, maxVal, sum`)
- **Reference:** [LeetCode 1373 — Maximum Sum BST in Binary Tree](https://leetcode.com/problems/maximum-sum-bst-in-binary-tree/)

---

## Problem Statement

Given a binary tree `root` (which may contain negative values and non-BST regions), return the **maximum sum of keys** of any **subtree** that is a **valid Binary Search Tree**. (An empty subtree is a valid BST of sum `0`.)

### Example
```text
          1
        /   \
       4     3
      / \   / \
     2   4 2   5
              / \
             4   6
Subtree rooted at 3 (with left=2, right=5(4,6)) is a valid BST with sum 3+2+5+4+6 = 20!
Output: 20
```

---

## How to Approach This Problem

Instead of running `isValidBST` at every node ($O(n^2)$), bubble up a **4-field summary** `SubtreeInfo { bool isBST; int minVal; int maxVal; int sum; }` in ONE $O(n)$ postorder pass:
- **Base case (`NULL`):** `{ true, INT_MAX, INT_MIN, 0 }` (identity element so any leaf satisfies `left.maxVal < leaf->val < right.minVal`!).
- **Combine at node `n`:**
  - Valid BST iff `L.isBST && R.isBST && L.maxVal < n->val && n->val < R.minVal`.
  - If valid: `total = n->val + L.sum + R.sum`, update `bestSum = max(bestSum, total)`, return `{ true, min(n->val, L.minVal), max(n->val, R.maxVal), total }`.
  - Else: return `{ false, 0, 0, 0 }`.

---

## Complexity
- **Time:** $O(n)$ — single postorder DFS.
- **Space:** $O(h)$ recursion stack.

---

## Implementation
- **C++ Solution:** [06-maximum-sum-bst-in-binary-tree.cpp](06-maximum-sum-bst-in-binary-tree.cpp)
