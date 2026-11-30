# 02. Invert Binary Tree (LeetCode #226)

- **Difficulty:** Easy
- **Pattern:** Top-Down Preorder DFS / BFS Pointer Swap
- **Reference:** [LeetCode 226 — Invert Binary Tree](https://leetcode.com/problems/invert-binary-tree/)

---

## Problem Statement

Given the `root` of a binary tree, invert (mirror) the tree by swapping every node's left and right subtrees, and return its root.

### Example
```text
Before:          4                  After:           4
               /   \                               /   \
              2     7                             7     2
             / \   / \                           / \   / \
            1   3 6   9                         9   6 3   1
```

---

## How to Approach This Problem

### Step 1: Spot the Trigger
Every node undergoes the exact same local structural transformation (`swap(node->left, node->right)`), independently of siblings $\rightarrow$ **Preorder DFS** or **BFS**.

### Step 2: Blueprint
1. Base case: if `root == NULL`, return `NULL`.
2. Swap `root->left` and `root->right`.
3. Recursively invert `root->left` and `root->right`.
4. Return `root`.

*(Important: Do NOT use Inorder traversal to swap! If you invert left, swap left & right, and then recurse on `right`, you just inverted the same subtree twice and never touched the other!)*

---

## Dry-Run Trace (`4(2(1,3), 7(6,9))`)

| Visit | Action | Resulting Children |
| :---: | :--- | :--- |
| `4` | Swap `2` and `7` | `4->left = 7`, `4->right = 2` |
| `7` | Swap `6` and `9` | `7->left = 9`, `7->right = 6` |
| `2` | Swap `1` and `3` | `2->left = 3`, `2->right = 1` |

---

## Complexity
- **Time:** $O(n)$ — swaps pointers at each of the $n$ nodes once.
- **Space:** $O(h)$ recursion stack (or $O(w)$ queue in BFS).

---

## Implementation
- **C++ Solution:** [02-invert-binary-tree.cpp](02-invert-binary-tree.cpp)
