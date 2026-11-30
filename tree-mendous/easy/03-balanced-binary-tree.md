# 03. Balanced Binary Tree (LeetCode #110)

- **Difficulty:** Easy
- **Pattern:** Bottom-Up Postorder DFS with `-1` Unbalanced Sentinel (Direct AVL Invariant!)
- **Reference:** [LeetCode 110 — Balanced Binary Tree](https://leetcode.com/problems/balanced-binary-tree/)

---

## Problem Statement

Given a binary tree, determine if it is **height-balanced**: for **every** node in the tree, the heights of its left and right subtrees differ by **at most 1** (the exact AVL tree balance condition!).

### Examples
```text
Balanced:       3              Unbalanced:        1
               / \                               / \
              9  20                             2   2
                /  \                           / \
               15   7                         3   3
Output: true                                 / \
                                            4   4
                               Output: false (node 1 has lh=3, rh=1)
```

---

## How to Approach This Problem

### Step 1: Avoid the $O(n^2)$ Top-Down Trap!
- Naive approach: at every node, call `height(node->left)` and `height(node->right)`, then recurse on `isBalanced(node->left) && isBalanced(node->right)`.
- Why that's slow: `height()` re-walks every subtree repeatedly $\rightarrow$ **$O(n^2)$** on skewed trees!

### Step 2: Bottom-Up Single-Pass with Sentinel `-1` ($O(n)$)
Write `checkHeight(TreeNode *n)` that returns:
- The subtree's height (`>= 0`) if balanced, OR
- **`-1`** immediately if any violation (`|lh - rh| > 1`) is detected anywhere below!
- Short-circuit: if `lh == -1` or `rh == -1`, propagate `-1` straight up without extra work!

---

## Dry-Run Trace (Unbalanced Example)

| Node | `lh` | `rh` | `|lh - rh|` | Returned |
| :--- | :---: | :---: | :---: | :---: |
| `4` (leaves) | `0` | `0` | `0` | `1` |
| `3` (left) | `1` | `1` | `0` | `2` |
| `2` (left) | `2` | `1` | `1` | `3` |
| `2` (right) | `0` | `0` | `0` | `1` |
| `1` (root) | `3` | `1` | **`2 > 1`** | **`-1` (false!)** |

---

## Complexity
- **Time:** $O(n)$ — each node is visited at most once.
- **Space:** $O(h)$ recursion stack.

---

## Implementation
- **C++ Solution:** [03-balanced-binary-tree.cpp](03-balanced-binary-tree.cpp)
