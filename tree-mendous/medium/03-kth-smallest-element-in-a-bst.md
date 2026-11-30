# 03. Kth Smallest Element in a BST (LeetCode #230)

- **Difficulty:** Medium
- **Pattern:** Iterative Inorder Stack with Early-Stop
- **Reference:** [LeetCode 230 — Kth Smallest Element in a BST](https://leetcode.com/problems/kth-smallest-element-in-a-bst/)

---

## Problem Statement

Given the `root` of a Binary Search Tree and an integer `k` (1-indexed), return the **`k`-th smallest** value among all nodes in the tree.

### Example
```text
        5
       / \
      3   6
     / \
    2   4
   /
  1
k = 3 -> Output: 3   (inorder: 1, 2, [3], 4, 5, 6)
```

---

## How to Approach This Problem

### Why Iterative Inorder Beats Collecting All $n$ Nodes
- Collecting the full inorder vector takes $O(n)$ time and $O(n)$ space even if `k = 1`!
- Using an **iterative inorder stack**:
  1. Push all left spine nodes (`curr = curr->left`).
  2. Pop the next smallest node, decrement `k--`.
  3. The moment `k == 0`, **return `curr->val` immediately!**
  4. Otherwise step `curr = curr->right`.
- Total time is **$O(h + k)$** — never visits the rest of the tree!
- *(Follow-up: If the BST is modified frequently with many `kthSmallest` queries, augment each node with `subtreeSize` to answer in $O(h)$ — see [`cmsc123/implementation/03-bst-augmented-subtree-size-and-kth.md`](../../cmsc123/implementation/03-bst-augmented-subtree-size-and-kth.md)!)*

---

## Dry-Run Trace (`k = 3`)

| Step | Stack (Bottom -> Top) | Popped | `k` After | Action |
| :---: | :--- | :---: | :---: | :--- |
| 1 | `[5, 3, 2, 1]` | `1` | `2` | `1->right` is NULL |
| 2 | `[5, 3, 2]` | `2` | `1` | `2->right` is NULL |
| 3 | `[5, 3]` | **`3`** | **`0`** | **Return `3`!** (`4, 5, 6` never popped!) |

---

## Complexity
- **Time:** $O(h + k)$ where $h$ is tree height.
- **Space:** $O(h)$ explicit stack.

---

## Implementation
- **C++ Solution:** [03-kth-smallest-element-in-a-bst.cpp](03-kth-smallest-element-in-a-bst.cpp)
