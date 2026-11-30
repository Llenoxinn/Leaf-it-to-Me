# 04. Diameter of Binary Tree (LeetCode #543)

- **Difficulty:** Easy
- **Pattern:** Bottom-Up Postorder DFS (Global Best vs. Upward Return)
- **Reference:** [LeetCode 543 — Diameter of Binary Tree](https://leetcode.com/problems/diameter-of-binary-tree/)

---

## Problem Statement

Given the `root` of a binary tree, return the length of its **diameter**: the number of **edges** on the longest path between **any two nodes** in the tree. This path may or may not pass through the root!

### Example
```text
        1
       / \
      2   3
     / \
    4   5
Output: 3   (path 4 -> 2 -> 1 -> 3 or 5 -> 2 -> 1 -> 3)
```

---

## How to Approach This Problem

### The Two-Role Postorder Insight
At any node `u`, the longest path that **bends through `u`** has edge length:
$$\text{through}(u) = \text{depth}(u.\text{left}) + \text{depth}(u.\text{right})$$
Meanwhile, what can `u` **report upward** to its parent? A path going up to the parent can only take **one** branch (cannot fork!), so `u` returns:
$$\text{upward}(u) = 1 + \max(\text{depth}(u.\text{left}), \text{depth}(u.\text{right}))$$
Update `best = max(best, lh + rh)` at every node in a single $O(n)$ postorder pass!

---

## Dry-Run Trace (`1(2(4,5), 3)`)

| Node | `lh` | `rh` | Candidate `lh + rh` | `best` | Returned `1 + max(lh, rh)` |
| :--- | :---: | :---: | :---: | :---: | :---: |
| `4`, `5`, `3` | `0` | `0` | `0` | `0` | `1` |
| `2` | `1` | `1` | `2` | `2` | `2` |
| `1` | `2` | `1` | **`3`** | **`3`** | `3` |

---

## Edge Cases & Pitfalls
1. **Longest path does NOT pass through the root:** Because `best` is updated at *every* node (not just the root), deep internal subtrees are handled automatically.
2. **Single node tree:** `lh = 0, rh = 0` $\rightarrow$ diameter is `0` edges.

---

## Complexity
- **Time:** $O(n)$ — single postorder traversal.
- **Space:** $O(h)$ recursion stack.

---

## Implementation
- **C++ Solution:** [04-diameter-of-binary-tree.cpp](04-diameter-of-binary-tree.cpp)
