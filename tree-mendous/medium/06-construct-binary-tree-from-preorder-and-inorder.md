# 06. Construct Binary Tree from Preorder and Inorder Traversal (LeetCode #105)

- **Difficulty:** Medium
- **Pattern:** Preorder Root Cursor + Inorder Subtree Partition
- **Reference:** [LeetCode 105 — Construct Binary Tree from Preorder and Inorder Traversal](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/)

---

## Problem Statement

Given two integer arrays `preorder` and `inorder` (all unique values) of the same binary tree, reconstruct and return the binary tree.

### Example
```text
preorder = [3, 9, 20, 15, 7]
inorder  = [9, 3, 15, 20, 7]

Output:     3
           / \
          9  20
            /  \
           15   7
```

---

## How to Approach This Problem

### Why Preorder + Inorder Uniquely Determines a Tree
1. **Preorder** visits `Root -> Left -> Right`, so the next unread element `preorder[preIdx++]` is **always the root** of the current subtree!
2. **Inorder** visits `Left -> Root -> Right`, so finding `rootVal` at index `mid` inside `inorder[inL .. inR]` cleanly partitions:
   - **Left subtree** = `inorder[inL .. mid - 1]`
   - **Right subtree** = `inorder[mid + 1 .. inR]`
3. Build `left` **before** `right` so `preIdx` advances in exact preorder order!
4. Precompute `val -> inorderIndex` in a hash map so finding `mid` is $O(1)$ instead of $O(n)$, reducing total runtime from $O(n^2)$ to **$O(n)$**!

---

## Dry-Run Trace

| Step | `preIdx` | Root Value | `inorder[inL..inR]` | `mid` | Left Range | Right Range |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| 1 | `0` | `3` | `[0..4]` | `1` | `[0..0]` | `[2..4]` |
| 2 | `1` | `9` | `[0..0]` | `0` | empty | empty |
| 3 | `2` | `20` | `[2..4]` | `3` | `[2..2]` | `[4..4]` |
| 4 | `3` | `15` | `[2..2]` | `2` | empty | empty |
| 5 | `4` | `7` | `[4..4]` | `4` | empty | empty |

---

## Complexity
- **Time:** $O(n)$ with index map ($O(n^2)$ without).
- **Space:** $O(n)$ for the index map + $O(h)$ recursion stack.

---

## Implementation
- **C++ Solution:** [06-construct-binary-tree-from-preorder-and-inorder.cpp](06-construct-binary-tree-from-preorder-and-inorder.cpp)
