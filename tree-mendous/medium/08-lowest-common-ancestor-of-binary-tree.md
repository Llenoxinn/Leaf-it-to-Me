# 08. Lowest Common Ancestor of a Binary Tree (LeetCode #236)

- **Difficulty:** Medium
- **Pattern:** Bottom-Up Postorder Signal Bubbling (No BST Ordering!)
- **Reference:** [LeetCode 236 — Lowest Common Ancestor of a Binary Tree](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/)

---

## Problem Statement

Given a **general binary tree** (NOT a BST — values are unsorted!) and two nodes `p` and `q` guaranteed to exist in the tree, find their **Lowest Common Ancestor (LCA)**.

### Example
```text
          3
        /   \
       5     1
      / \   / \
     6   2 0   8
        / \
       7   4
p = 5, q = 1 -> LCA = 3
p = 5, q = 4 -> LCA = 5
```

---

## How to Approach This Problem

Unlike LC #235 (BST), we cannot prune left vs right by comparing values — we must search **both** subtrees via postorder DFS:
1. **Base Case:** If `root == NULL || root == p || root == q`, immediately return `root`!
2. Search `leftRes = lca(root->left, p, q)` and `rightRes = lca(root->right, p, q)`.
3. **Decision at `root`:**
   - If **both** `leftRes != NULL` and `rightRes != NULL`: one target was found on the left and the other on the right $\rightarrow$ **`root` is the LCA!**
   - Otherwise, bubble up whichever side is non-NULL (`leftRes != NULL ? leftRes : rightRes`).

---

## Complexity
- **Time:** $O(n)$ — visits every node at most once.
- **Space:** $O(h)$ recursion stack.

---

## Implementation
- **C++ Solution:** [08-lowest-common-ancestor-of-binary-tree.cpp](08-lowest-common-ancestor-of-binary-tree.cpp)
