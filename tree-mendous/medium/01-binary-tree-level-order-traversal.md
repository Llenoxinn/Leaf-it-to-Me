# 01. Binary Tree Level Order Traversal (LeetCode #102)

- **Difficulty:** Medium
- **Pattern:** Queue-Based BFS with `levelSize` Snapshot
- **Reference:** [LeetCode 102 — Binary Tree Level Order Traversal](https://leetcode.com/problems/binary-tree-level-order-traversal/)

---

## Problem Statement

Given the `root` of a binary tree, return the **level-order traversal** of its nodes' values grouped by level (from left to right, top to bottom).

### Example
```text
        3
       / \
      9  20
        /  \
       15   7
Output: [[3], [9, 20], [15, 7]]
```

---

## How to Approach This Problem

### The `levelSize = q.size()` Snapshot Trick
A standard queue BFS visits nodes in level order, but how do we know **where one level ends and the next begins**?
- Before looping over the current level, save `int levelSize = q.size();`.
- Pop **exactly `levelSize` nodes**, pushing their non-NULL left and right children into the back of `q`.
- Every child pushed during the loop belongs strictly to the **next** level!

---

## Dry-Run Trace

| Layer | `levelSize` | Popped Nodes | Queue After Layer | Level Output |
| :---: | :---: | :--- | :--- | :--- |
| 0 | `1` | `3` | `[9, 20]` | `[3]` |
| 1 | `2` | `9`, `20` | `[15, 7]` | `[9, 20]` |
| 2 | `2` | `15`, `7` | `[]` | `[15, 7]` |

---

## Complexity
- **Time:** $O(n)$ — each node is enqueued and dequeued once.
- **Space:** $O(w) \le O(n)$ where $w$ is the maximum width of any level.

---

## Implementation
- **C++ Solution:** [01-binary-tree-level-order-traversal.cpp](01-binary-tree-level-order-traversal.cpp)
