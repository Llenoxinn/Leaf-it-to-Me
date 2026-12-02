# 01. Binary Tree Maximum Path Sum (LeetCode #124)

- **Difficulty:** Hard
- **Pattern:** Bottom-Up Postorder DP (Clamped Upward Gain vs. Forked Root Sum)
- **Reference:** [LeetCode 124 — Binary Tree Maximum Path Sum](https://leetcode.com/problems/binary-tree-maximum-path-sum/)

---

## Problem Statement

A **path** in a binary tree is a sequence of nodes where each pair of adjacent nodes has an edge connecting them, and a node appears at most once. The path sum is the sum of node values along the path. Return the **maximum path sum** of any **non-empty** path.

### Examples

```text
Example 1:
       -10
       /  \
      9   20
         /  \
        15   7
Output: 42   (15 -> 20 -> 7 = 42)

Example 2:
    -3
Output: -3   (must pick at least one node!)
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Any non-empty path bends at a unique highest node `u` (the turning point). Computing the best downward single arm from `u`'s left and right subtrees gives both the forked path through `u` and the single-branch gain returned to `u`'s parent $\rightarrow$ **Bottom-Up Postorder DP**.

### 2. Brute Force Bottleneck
Enumerating paths between all $\binom{n}{2}$ pairs of nodes takes $O(n^2)$ or $O(n^3)$. Single postorder DP evaluates each node once in $O(n)$.

### 3. Data Structure Design
Inside `TreeArena`:
- **Recursive Postorder DP:** Returns `t.val[u] + max(lg, rg)` where `lg = max(0, gain(left))` and `rg = max(0, gain(right))` (clamped at `0` so negative subtrees are ignored), while updating `best = max(best, t.val[u] + lg + rg)`.
- **Iterative Postorder Stack DP:** Simulates postorder using `{u, ready}` stack frames and a `gain[u]` array, avoiding call-stack overflow on deep skewed trees.

### 4. Algorithm Blueprint
1. Initialize `best = INT_MIN`.
2. For each node `u` in postorder:
   - `lg = max(0, gain(left[u]))`, `rg = max(0, gain(right[u]))`.
   - Update `best = max(best, val[u] + lg + rg)`.
   - Propagate `gain[u] = val[u] + max(lg, rg)` upward.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive Clamped-Gain DFS** | $O(n)$ | $O(h)$ call stack | Compute `lg`/`rg` on unwind | Minimal code; recursion depth $O(n)$ on skewed trees |
| **Iterative Postorder Stack DP** | $O(n)$ | $O(n)$ `gain[]` + stack | Explicit `{u, ready}` stack + `gain[]` table | Stack-overflow safe on $10^5$-node skewed chains |

---

## Step-by-Step Dry-Run Trace (`[-10, 9, 20, null, null, 15, 7]`)

| Postorder Node | `lg` (clamped) | `rg` (clamped) | `through = val + lg + rg` | `best` | Returned `val + max(lg, rg)` |
| :---: | :---: | :---: | :---: | :---: | :---: |
| `9` | `0` | `0` | `9` | `9` | `9` |
| `15` | `0` | `0` | `15` | `15` | `15` |
| `7` | `0` | `0` | `7` | `15` | `7` |
| `20` | `15` | `7` | **`42`** | **`42`** | `35` |
| `-10` | `9` | `35` | `34` | `42` | `25` |

---

## Edge Cases & Common Pitfalls

1. **All-negative tree (`[-3]`):** Initializing `best = 0` wrongly allows an empty path (`0` instead of `-3`). Always initialize `best = INT_MIN`.
2. **Forking upward:** Returning `t.val[u] + lg + rg` to the parent turns a path into a branching tree (invalid!). Upward return MUST pick only `max(lg, rg)`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [01-binary-tree-maximum-path-sum.cpp](01-binary-tree-maximum-path-sum.cpp) — tests both `maxPathSumDFS` and `maxPathSumIterative`.
- **Pure Raw-Array C++ (Zero STL):** [01-binary-tree-maximum-path-sum-array.cpp](01-binary-tree-maximum-path-sum-array.cpp) — runs both on `RawTree` with raw `PostFrame` stack and `gain[]` array.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — each node processed once.
- **Space Complexity:** $O(h)$ stack for recursive DFS; $O(n)$ for iterative postorder `gain[]` table.
