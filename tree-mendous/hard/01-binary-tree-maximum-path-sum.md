# 01. Binary Tree Maximum Path Sum (LeetCode #124)

- **Difficulty:** Hard
- **Pattern:** Bottom-Up Postorder Clamped Gain + Split-at-Node Max
- **Reference:** [LeetCode 124 — Binary Tree Maximum Path Sum](https://leetcode.com/problems/binary-tree-maximum-path-sum/)

---

## Problem Statement

A **path** in a binary tree is any sequence of nodes connected by parent-child edges (each node visited at most once; need not pass through root). Return the **maximum path sum** of any non-empty path (node values may be **negative**!).

### Example
```text
       -10
       /  \
      9    20
          /  \
         15   7
Output: 42   (path 15 -> 20 -> 7)
```

---

## How to Approach This Problem

Just like **Diameter (LC #543)**, separate **best path bending at `n`** from **best single-branch gain returned upward**:
1. Compute `leftGain = max(0, maxGain(n->left))` and `rightGain = max(0, maxGain(n->right))`.
   - Clamping at `0` means: *"if a child subtree has a negative sum, ignore it!"*
2. Update global best: `best = max(best, n->val + leftGain + rightGain)`.
3. Return upward to parent: `n->val + max(leftGain, rightGain)` (only ONE branch can continue upward!).
4. Initialize `best = INT_MIN` (NOT `0` — handles all-negative trees like `[-3]`, where answer is `-3`!).

---

## Dry-Run Trace (`-10(9, 20(15, 7))`)

| Node | `leftGain` | `rightGain` | Split `val + L + R` | `best` | Returned `val + max(L, R)` |
| :---: | :---: | :---: | :---: | :---: | :---: |
| `9` | `0` | `0` | `9` | `9` | `9` |
| `15` | `0` | `0` | `15` | `15` | `15` |
| `7` | `0` | `0` | `7` | `15` | `7` |
| `20` | `15` | `7` | **`42`** | **`42`** | `35` |
| `-10` | `9` | `35` | `34` | `42` | `25` |

---

## Complexity
- **Time:** $O(n)$ — single postorder DFS.
- **Space:** $O(h)$ recursion stack.

---

## Implementation
- **C++ Solution:** [01-binary-tree-maximum-path-sum.cpp](01-binary-tree-maximum-path-sum.cpp)
