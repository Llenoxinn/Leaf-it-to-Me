# 07. Binary Tree Right Side View (LeetCode #199)

- **Difficulty:** Medium
- **Pattern:** Level-Order BFS Last-Node Snapshot / Right-First Preorder DFS
- **Reference:** [LeetCode 199 — Binary Tree Right Side View](https://leetcode.com/problems/binary-tree-right-side-view/)

---

## Problem Statement

Given the `root` of a binary tree, imagine yourself standing on the **right side** of it, and return the values of the nodes you can see ordered from **top to bottom** (one node per depth level).

### Examples

```text
Example 1:
        1          <- visible: 1
       / \
      2   3        <- visible: 3
       \   \
        5   4      <- visible: 4
       /
      7            <- visible: 7 (peeking out from deeper left subtree!)
Output: [1, 3, 4, 7]

Example 2:
Input:  root = [1, null, 3]
Output: [1, 3]
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Asking for **"one rightmost node per level from top to bottom"** immediately points to **Level-Order BFS** (taking the last node `i == levelSize - 1`) or **Right-First Preorder DFS** (`Root -> Right -> Left`, recording the very first node seen at each new depth!).

### 2. Brute Force Bottleneck
Following only `t.right[root]` misses deeper branches hidden inside the left subtree (like node `7` above!). Collecting full level arrays first wastes memory storing hidden nodes on every level when only one integer per depth is needed.

### 3. Data Structure Design
Inside `TreeArena`:
- **BFS:** Queue holds node indices; only `i == levelSize - 1` appends to `view`.
- **Right-First Preorder DFS:** Visits `right` before `left`, appending `t.val[u]` whenever `depth == (int)view.size()`.

### 4. Algorithm Blueprint
- **BFS:** Enqueue `root`. For each level of size `levelSize`, pop `levelSize` nodes pushing non-`-1` children left-then-right; when `i == levelSize - 1`, append `t.val[curr]`.
- **Right-First DFS:** `if (u == -1) return; if (depth == (int)view.size()) view.push_back(t.val[u]); dfs(t.right[u], depth + 1); dfs(t.left[u], depth + 1);`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Queue BFS (`i == levelSize - 1`)** | $O(n)$ | $O(w) \le O(n)$ queue | Snapshot level size; push last node | Iterative, stack-safe on skewed trees |
| **Right-First Preorder DFS** | $O(n)$ | $O(h)$ call stack | Visit `right` before `left`; first at depth wins | Minimal $O(h)$ auxiliary memory on balanced/wide trees |

---

## Step-by-Step Dry-Run Trace (`[1, 2(null, 5(7)), 3(null, 4)]` with Right-First DFS)

| Call `(node, depth)` | `view.size()` | Condition `depth == view.size()` | `view` After |
| :---: | :---: | :--- | :--- |
| `(1, 0)` | `0` | Yes $\rightarrow$ push `1` | `[1]` |
| `(3, 1)` | `1` | Yes $\rightarrow$ push `3` | `[1, 3]` |
| `(4, 2)` | `2` | Yes $\rightarrow$ push `4` | `[1, 3, 4]` |
| `(2, 1)` | `3` | No (`1 != 3`) | `[1, 3, 4]` |
| `(5, 2)` | `3` | No (`2 != 3`) | `[1, 3, 4]` |
| `(7, 3)` | `3` | **Yes $\rightarrow$ push `7`** | **`[1, 3, 4, 7]`** |

---

## Edge Cases & Common Pitfalls

1. **Walking only `right` pointers:** Fails whenever the left subtree goes deeper than the right subtree.
2. **Empty tree (`root == -1`):** Returns `[]`.
3. **Left-only chain:** Right-first DFS still visits every node down the left chain and records every depth cleanly.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [07-binary-tree-right-side-view.cpp](07-binary-tree-right-side-view.cpp) — tests both `rightSideViewBFS` and `rightSideViewDFS`.
- **Pure Raw-Array C++ (Zero STL):** [07-binary-tree-right-side-view-array.cpp](07-binary-tree-right-side-view-array.cpp) — runs both on `RawTree` and a raw circular queue.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — every node visited once.
- **Space Complexity:** $O(w)$ auxiliary for BFS; $O(h)$ auxiliary for Right-First DFS.
