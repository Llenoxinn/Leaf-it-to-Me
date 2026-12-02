# 11. Count Good Nodes in Binary Tree (LeetCode #1448)

- **Difficulty:** Medium
- **Pattern:** Top-Down Preorder Max-So-Far DFS / Iterative `(node, maxSoFar)` Stack
- **Reference:** [LeetCode 1448 — Count Good Nodes in Binary Tree](https://leetcode.com/problems/count-good-nodes-in-binary-tree/)

---

## Problem Statement

Given a binary tree `root`, a node `X` is named **good** if in the path from `root` to `X` there are **no nodes** with a value **strictly greater than** `X.val`. Return the number of good nodes in the binary tree.

### Examples

```text
Example 1:
        3 (*)
       / \
      1   4 (*)
     /   / \
   3(*) 1   5 (*)
Output: 4   (nodes marked (*): 3, 4, 3, 5)

Example 2:
      3 (*)
     /
    3 (*)
   / \
  4(*)2
Output: 3
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Whether node `X` is good depends exclusively on the **maximum value along the ancestor path above `X`**. Passing a running state (`maxSoFar`) downward from parent to children is classic **Top-Down Preorder DFS**.

### 2. Brute Force Bottleneck
Tracking a list of all ancestors from root to `X` and computing `max` at every node takes $O(n \cdot h)$ time. Passing one single integer `maxSoFar` reduces per-node work to $O(1)$!

### 3. Data Structure Design
Inside `TreeArena`:
- **Recursive Preorder DFS:** Passes `maxSoFar` by value so backtracking happens automatically when frames unwind.
- **Iterative Stack DFS:** Pushes `GoodFrame { int u; int maxSoFar; }` onto an explicit stack to prevent call-stack overflow on deep skewed trees.

### 4. Algorithm Blueprint
1. Base case: `u == -1` returns `0`; seed `maxSoFar` with `t.val[root]` (or `INT_MIN`).
2. Check `good = (t.val[u] >= maxSoFar) ? 1 : 0`.
3. Update `nextMax = max(maxSoFar, t.val[u])`.
4. Return `good + count(left, nextMax) + count(right, nextMax)`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive Top-Down Max-So-Far DFS** | $O(n)$ | $O(h)$ call stack | Pass `maxSoFar` by value down the tree | Cleanest 6-line recursive logic |
| **Iterative `(node, maxSoFar)` Stack DFS** | $O(n)$ | $O(h)$ explicit stack | Store path max inside each stack frame | Immune to stack overflow on $10^5$-deep skewed paths |

---

## Step-by-Step Dry-Run Trace (`[3, 1, 4, 3, null, 1, 5]`)

| Visit `u` | Incoming `maxSoFar` | `val[u] >= maxSoFar`? | `nextMax` | Good Count |
| :---: | :---: | :---: | :---: | :---: |
| `3` | `-inf` | **Yes** | `3` | `1` |
| `1` (left) | `3` | No (`1 < 3`) | `3` | `1` |
| `3` (left-left) | `3` | **Yes** (`3 >= 3`) | `3` | `2` |
| `4` (right) | `3` | **Yes** | `4` | `3` |
| `1` (right-left) | `4` | No | `4` | `3` |
| `5` (right-right) | `4` | **Yes** | `5` | **`4`** |

---

## Edge Cases & Common Pitfalls

1. **Equal ancestor values (`3 -> 3`):** A node equal to the ancestor maximum **IS good** (`val >= maxSoFar`, not `>`!).
2. **Negative node values:** Never initialize `maxSoFar = 0`! Initialize with `t.val[root]` or `INT_MIN` so negative roots (`[-1]`) are properly counted as good (`1`).

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [11-count-good-nodes-in-binary-tree.cpp](11-count-good-nodes-in-binary-tree.cpp) — tests both `goodNodesDFS` and `goodNodesIterative` (including all-negative trees and equal-value paths).
- **Pure Raw-Array C++ (Zero STL):** [11-count-good-nodes-in-binary-tree-array.cpp](11-count-good-nodes-in-binary-tree-array.cpp) — runs both solutions on `RawTree` and a raw `GoodFrame` array stack.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — visits every node once.
- **Space Complexity:** $O(h)$ recursion/explicit stack space.
