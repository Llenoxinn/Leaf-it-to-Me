# 05. Delete Node in a BST (LeetCode #450)

- **Difficulty:** Medium
- **Pattern:** 3-Case Recursive BST Deletion + Inorder Successor
- **Reference:** [LeetCode 450 — Delete Node in a BST](https://leetcode.com/problems/delete-node-in-a-bst/)

---

## Problem Statement

Given the `root` of a BST and an integer `key`, delete the node with value `key` if present, preserving the BST property, and return the (possibly updated) root.

### Example
```text
        5                          5
       / \    deleteNode(3)       / \
      3   6   ============>      4   6
     / \   \                    /     \
    2   4   7                  2       7
```

---

## How to Approach This Problem

### Clean Recursive Return-Root Pattern
Let `deleteNode(root, key)` return the **new subtree root** after deletion:
1. If `root == NULL`, return `NULL`.
2. If `key < root->val`: `root->left = deleteNode(root->left, key); return root;`.
3. If `key > root->val`: `root->right = deleteNode(root->right, key); return root;`.
4. **Found (`key == root->val`) — 3 Cases:**
   - **0 or 1 child (`left == NULL`):** Save `TreeNode *r = root->right; delete root; return r;`.
   - **1 child (`right == NULL`):** Save `TreeNode *l = root->left; delete root; return l;`.
   - **2 children:** Find inorder successor `succ = minNode(root->right)`. Copy `root->val = succ->val`. Recursively delete `succ->val` from `root->right`: `root->right = deleteNode(root->right, succ->val)`.

---

## Edge Cases & Pitfalls
1. **Deleting the root itself:** Returning the new root handles this cleanly without special cases.
2. **Memory leaks:** Always `delete` the unlinked node before returning its child!

---

## Complexity
- **Time:** $O(h)$ — follows one root-to-target-to-successor path.
- **Space:** $O(h)$ recursion stack.

---

## Implementation
- **C++ Solution:** [05-delete-node-in-a-bst.cpp](05-delete-node-in-a-bst.cpp)
