# 01. Maximum Depth of Binary Tree (LeetCode #104)

- **Difficulty:** Easy
- **Pattern:** Bottom-Up Postorder DFS / Level-Order BFS
- **Reference:** [LeetCode 104 — Maximum Depth of Binary Tree](https://leetcode.com/problems/maximum-depth-of-binary-tree/)

---

## Problem Statement

Given the `root` of a binary tree, return its **maximum depth** — the number of **nodes** along the longest path from the root node down to the farthest leaf node. *(Note: LeetCode counts nodes so `depth(null) = 0`, whereas CMSC 123 edge-height uses `height(null) = -1`.)*

### Examples

```text
Example 1:
        3
       / \
      9  20
        /  \
       15   7
Input:  root = [3, 9, 20, null, null, 15, 7]
Output: 3   (path 3 -> 20 -> 15 or 3 -> 20 -> 7)

Example 2:
Input:  root = [1, null, 2]
Output: 2

Example 3:
Input:  root = []
Output: 0
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Keywords like **"maximum depth"**, **"height"**, or **"longest root-to-leaf path"** ask for a subtree summary computed purely from the left and right child summaries. That immediately points to **Bottom-Up Postorder DFS**, with **Level-Order BFS** as an iterative layer-counting alternative.

### 2. Brute Force Bottleneck
Enumerating every root-to-leaf path as explicit lists takes $O(n \cdot h)$ memory if paths are materialized. Instead, we only need a single integer per subtree — the maximum depth below each node — which shrinks the work to $O(n)$ time.

### 3. Data Structure Design
Using an index-based `TreeArena` (`val[]`, `left[]`, `right[]`, with `-1` as null):
- **DFS** passes integer node index `u` and lets the call stack hold at most $h$ active frames.
- **BFS** stores integer node indices in a FIFO queue and snapshots `levelSize = q.size()` at the start of every layer so each full while-loop iteration corresponds to exact depth `+1`.

### 4. Algorithm Blueprint
- **Postorder DFS:**
  1. If `u == -1`, return `0`.
  2. Compute `lh = maxDepthDFS(t, t.left[u])` and `rh = maxDepthDFS(t, t.right[u])`.
  3. Return `1 + max(lh, rh)`.
- **Level-Order BFS:**
  1. If `root == -1`, return `0`.
  2. Push `root` into queue `q`, set `levels = 0`.
  3. While `q` is non-empty, snapshot `levelSize`, pop `levelSize` nodes pushing non-`-1` children, then increment `levels`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Bottom-Up Postorder DFS** | $O(n)$ | $O(h)$ call stack | `1 + max(left, right)` | Concise; uses $O(\log n)$ space on balanced trees, $O(n)$ stack on skewed trees |
| **Iterative Level-Order BFS** | $O(n)$ | $O(w) \le O(n)$ queue | Snapshot `levelSize` per layer | Avoids recursion stack overflow on deep skewed trees, but uses $O(n)$ queue on wide complete trees |

Both algorithms achieve the information-theoretic $O(n)$ time lower bound (every node must be inspected at least once). Choose **DFS** when the tree is shallow/balanced ($h \ll w$) and **BFS** when deep skewed paths risk call-stack overflow.

---

## Step-by-Step Dry-Run Trace (`[3, 9, 20, null, null, 15, 7]`)

| Postorder Call | `left` Depth | `right` Depth | Returned `1 + max(L, R)` |
| :--- | :---: | :---: | :---: |
| `maxDepthDFS(9)` | `0` | `0` | `1` |
| `maxDepthDFS(15)` | `0` | `0` | `1` |
| `maxDepthDFS(7)` | `0` | `0` | `1` |
| `maxDepthDFS(20)` | `1` | `1` | `2` |
| `maxDepthDFS(3)` | `1` | `2` | **`3`** |

---

## Edge Cases & Common Pitfalls

1. **Empty tree (`root == -1`):** Must return `0` (not `-1` in LeetCode's node-count convention).
2. **Single-node tree:** Left and right are both `-1` (`0`), returning `1`.
3. **Skewed tree ($h = n$):** Recursive DFS hits recursion depth $n$; BFS uses only queue size `1` per level.
4. **Wide complete tree ($w \approx n/2$):** BFS queue peaks around $n/2$, whereas DFS stack stays $O(\log n)$.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [01-maximum-depth-of-binary-tree.cpp](01-maximum-depth-of-binary-tree.cpp) — uses `TreeArena` (`vector<int>`) and `queue<int>`, testing both `maxDepthDFS` and `maxDepthBFS`.
- **Pure Raw-Array C++ (Zero STL):** [01-maximum-depth-of-binary-tree-array.cpp](01-maximum-depth-of-binary-tree-array.cpp) — uses `RawTree` and a fixed circular array queue with `#define MAX_NODES 1024`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — both DFS and BFS visit every node exactly once.
- **Space Complexity:** $O(h)$ for DFS ($O(\log n)$ balanced, $O(n)$ skewed); $O(w)$ for BFS where $w$ is maximum tree width ($O(n)$ worst case).
