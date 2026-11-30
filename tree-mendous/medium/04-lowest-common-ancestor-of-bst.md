# 04. Lowest Common Ancestor of a BST (LeetCode #235)

- **Difficulty:** Medium
- **Pattern:** BST Directional Split-Point Walk ($O(h)$ time, $O(1)$ space!)
- **Reference:** [LeetCode 235 — Lowest Common Ancestor of a Binary Search Tree](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/)

---

## Problem Statement

Given a Binary Search Tree `root` and two nodes `p` and `q` in the BST, return their **Lowest Common Ancestor (LCA)** — the lowest node that has both `p` and `q` as descendants (a node is allowed to be a descendant of itself).

### Example
```text
          6
        /   \
       2     8
      / \   / \
     0   4 7   9
        / \
       3   5
p = 2, q = 8 -> LCA = 6   (split at 6!)
p = 2, q = 4 -> LCA = 2   (2 is an ancestor of 4!)
```

---

## How to Approach This Problem

### The BST Split-Point Rule
Start `curr = root` and compare `p->val` and `q->val` against `curr->val`:
1. If **both** `p->val < curr->val` and `q->val < curr->val`: LCA must lie strictly in `curr->left` $\rightarrow$ `curr = curr->left`.
2. If **both** `p->val > curr->val` and `q->val > curr->val`: LCA must lie strictly in `curr->right` $\rightarrow$ `curr = curr->right`.
3. **Otherwise** (`p` and `q` diverge to opposite sides, OR `curr` equals `p` or `q`): **`curr` IS the exact split point (LCA)!**

---

## Complexity
- **Time:** $O(h)$ — follows one root-to-LCA path ($O(\log n)$ balanced, $O(n)$ skewed).
- **Space:** $O(1)$ — completely iterative!

---

## Implementation
- **C++ Solution:** [04-lowest-common-ancestor-of-bst.cpp](04-lowest-common-ancestor-of-bst.cpp)
