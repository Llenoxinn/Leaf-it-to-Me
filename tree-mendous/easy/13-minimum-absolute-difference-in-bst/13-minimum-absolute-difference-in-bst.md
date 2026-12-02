# 13. Minimum Absolute Difference in BST (LeetCode #530)

- **Difficulty:** Easy
- **Pattern:** BST Inorder Adjacent Pair Diff / Morris $O(1)$-Space Inorder
- **Reference:** [LeetCode 530 — Minimum Absolute Difference in BST](https://leetcode.com/problems/minimum-absolute-difference-in-bst/)

---

## Problem Statement

Given the `root` of a Binary Search Tree (BST) with at least two nodes, return the **minimum absolute difference** between the values of any two different nodes in the tree.

### Examples

```text
Example 1:
      4
     / \
    2   6
   / \
  1   3
Output: 1   (|2 - 1| = 1 or |3 - 2| = 1)

Example 2:
        1
       / \
      0   48
         /  \
        12  49
Output: 1   (|49 - 48| = 1)
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
The closest pair of numbers in any sorted sequence **must be adjacent**. Since a BST's inorder traversal yields nodes in ascending sorted order, the global minimum difference across all $\binom{n}{2}$ pairs is simply the minimum of `(val[curr] - val[prev])` over adjacent inorder visits!

### 2. Brute Force Bottleneck
Comparing every pair of nodes takes $O(n^2)$, and extracting all values into a vector wastes $O(n)$ memory. Tracking only `prevIdx` during an inorder traversal reduces space to $O(h)$ recursively — or **$O(1)$ auxiliary space** with Morris Inorder!

### 3. Data Structure Design
Inside `TreeArena`:
- **Recursive Inorder:** Tracks `prev` index and `bestDiff` (`INT_MAX`) across `left -> curr -> right`.
- **Morris Inorder:** Temporarily threads `t.right[pred] = curr`, tracks `prev` and `bestDiff`, and restores every modified link cleanly before returning.

### 4. Algorithm Blueprint
1. Initialize `prev = -1`, `best = INT_MAX`.
2. During inorder visit of `curr`:
   - If `prev != -1`: `diff = t.val[curr] - t.val[prev]`, update `best = min(best, diff)`.
   - Set `prev = curr`.
3. Return `best`.

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Time | Space (Aux) | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive Inorder `prev` Tracking** | $O(n)$ | $O(h)$ call stack | Compare consecutive sorted visits | Simple and clean; recursion depth $O(h)$ |
| **Morris Inorder Traversal** | **$O(n)$** | **$O(1)$** | Predecessor threading without stack | Optimal $O(1)$ auxiliary space |

---

## Step-by-Step Dry-Run Trace (`[4, 2, 6, 1, 3]`)

| Inorder Visit | `prev` | `val[curr] - val[prev]` | `best` |
| :---: | :---: | :---: | :---: |
| `1` | `-1` | — | `INT_MAX` |
| `2` | `1` | `2 - 1 = 1` | **`1`** |
| `3` | `2` | `3 - 2 = 1` | `1` |
| `4` | `3` | `4 - 3 = 1` | `1` |
| `6` | `4` | `6 - 4 = 2` | `1` |

---

## Edge Cases & Common Pitfalls

1. **Comparing only parent vs. child:** In `[236, 104, 701, null, 227, null, 911]`, `227` and `236` have difference `9`, even though `227` is a grandchild of `236`! Full inorder tracking catches cross-branch neighbors automatically.
2. **Duplicate values (generalized BST):** Inorder difference gives `0` cleanly when `prev <= curr`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [13-minimum-absolute-difference-in-bst.cpp](13-minimum-absolute-difference-in-bst.cpp) — tests both `minDiffDFS` and `minDiffMorris` (including the grandchild-closer-than-parent case `[236, 104, 701, null, 227, null, 911]`).
- **Pure Raw-Array C++ (Zero STL):** [13-minimum-absolute-difference-in-bst-array.cpp](13-minimum-absolute-difference-in-bst-array.cpp) — runs both solutions on `RawTree`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — single inorder sweep.
- **Space Complexity:** $O(h)$ for recursive DFS; **$O(1)$** auxiliary space for Morris Inorder.
