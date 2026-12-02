# 01. Binary Tree Level Order Traversal (LeetCode #102)

- **Difficulty:** Medium
- **Pattern:** Queue BFS with Level-Size Snapshot / Depth-Indexed Preorder DFS
- **Reference:** [LeetCode 102 — Binary Tree Level Order Traversal](https://leetcode.com/problems/binary-tree-level-order-traversal/)

---

## Problem Statement

Given the `root` of a binary tree, return the **level order traversal** of its nodes' values (from left to right, level by level).

### Examples

```text
Example 1:
        3
       / \
      9  20
        /  \
       15   7
Output: [[3], [9, 20], [15, 7]]

Example 2:
Input:  root = [1]
Output: [[1]]

Example 3:
Input:  root = []
Output: []
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Grouping nodes **level by level** calls directly for **Breadth-First Search (BFS)** with a FIFO queue, snapping `levelSize = q.size()` before dequeuing each wave. Alternatively, a **Preorder DFS** carrying `depth` appends directly to `levels[depth]` in left-to-right order.

### 2. Brute Force Bottleneck
Finding the height $h$ first and running a separate DFS per depth $d = 0 \dots h-1$ scans the upper levels repeatedly, costing $O(n \cdot h)$ time ($O(n^2)$ on skewed trees). One BFS or one depth-indexed DFS visits every node once in $O(n)$.

### 3. Data Structure Design
Inside `TreeArena`:
- **BFS:** `queue<int>` holds node indices; snapshotting `levelSize` separates layers cleanly without sentinel markers (`-1` or `NULL`).
- **DFS:** Passes `depth` down left-then-right (`preorder`); whenever `depth == levels.size()`, opens a new layer bucket.

### 4. Algorithm Blueprint
- **BFS:**
  1. If `root == -1`, return empty result.
  2. Push `root`. While `!q.empty()`, capture `levelSize = q.size()`.
  3. Pop `levelSize` nodes into `layer`, enqueuing non-`-1` left and right children.
- **Depth-Indexed DFS:**
  1. If `u == -1`, return.
  2. If `depth == (int)levels.size()`, push an empty layer.
  3. Append `t.val[u]` to `levels[depth]`.
  4. Recurse `(t.left[u], depth + 1)`, then `(t.right[u], depth + 1)`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space (Aux) | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Queue BFS (`levelSize` Snapshot)** | $O(n)$ | $O(w) \le O(n)$ | Dequeue wave-by-wave | Natural breadth order; stack-safe on tall skewed trees |
| **Depth-Indexed Preorder DFS** | $O(n)$ | $O(h)$ call stack | Index directly into `levels[depth]` | Lower auxiliary memory on wide complete trees ($O(\log n)$ vs $O(n)$) |

*(Note: Total output storage is always $\Theta(n)$, while auxiliary traversal space differs between $O(w)$ for BFS and $O(h)$ for DFS.)*

---

## Step-by-Step Dry-Run Trace (`[3, 9, 20, null, null, 15, 7]`)

| Iteration | `levelSize` | Popped Nodes | Enqueued Next | Recorded Layer |
| :---: | :---: | :--- | :--- | :--- |
| `1` | `1` | `3` | `9, 20` | `[3]` |
| `2` | `2` | `9, 20` | `15, 7` | `[9, 20]` |
| `3` | `2` | `15, 7` | *(none)* | `[15, 7]` |

---

## Edge Cases & Common Pitfalls

1. **Forgetting to freeze `levelSize`:** Writing `for (int i = 0; i < (int)q.size(); i++)` inside the loop merges newly pushed children into the current level because `q.size()` mutates on every `push`!
2. **Empty tree:** Must return `[]` rather than `[[]]`.
3. **Skewed tree:** Produces $n$ single-element layers `[[1], [2], ...]`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [01-binary-tree-level-order-traversal.cpp](01-binary-tree-level-order-traversal.cpp) — tests both `levelOrderBFS` and `levelOrderDFS`.
- **Pure Raw-Array C++ (Zero STL):** [01-binary-tree-level-order-traversal-array.cpp](01-binary-tree-level-order-traversal-array.cpp) — stores flattened level groups (`levelStart[]`, `levelLen[]`, `flatVals[]`) using a raw circular queue and DFS without `vector`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — each node is visited once.
- **Space Complexity:** $O(w)$ auxiliary for BFS, $O(h)$ auxiliary for DFS; $O(n)$ total including output.
