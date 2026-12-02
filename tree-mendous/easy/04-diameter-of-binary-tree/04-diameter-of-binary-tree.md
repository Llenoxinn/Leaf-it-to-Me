# 04. Diameter of Binary Tree (LeetCode #543)

- **Difficulty:** Easy
- **Pattern:** Bottom-Up Postorder DFS (Global Best vs. Upward Return)
- **Reference:** [LeetCode 543 — Diameter of Binary Tree](https://leetcode.com/problems/diameter-of-binary-tree/)

---

## Problem Statement

Given the `root` of a binary tree, return the length of its **diameter** — the number of **edges** on the longest path between **any two nodes** in the tree. This path may or may not pass through the root.

### Examples

```text
Example 1:
        1
       / \
      2   3
     / \
    4   5
Output: 3   (path 4 -> 2 -> 1 -> 3 or 5 -> 2 -> 1 -> 3)

Example 2:
  1
 /
2
Output: 1

Example 3:
  42
Output: 0
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Any longest path in a tree bends at some highest node `u` (its lowest common ancestor of the two endpoints). That immediately decomposes into left height + right height at every candidate turning point `u` $\rightarrow$ **Bottom-Up Postorder DFS**.

### 2. Brute Force Bottleneck
Computing `height(t.left[u]) + height(t.right[u])` top-down at every node `u` and then recursing into children re-measures every subtree multiple times, degrading to $O(n^2)$ on skewed chains.

### 3. Data Structure Design
Using `TreeArena`, a single postorder traversal tracks a reference `bestDiameter` alongside the upward return value:
- **Path bending through `u`:** `lh + rh` (candidate to maximize `bestDiameter`).
- **Upward arm reported to parent:** `1 + max(lh, rh)` (cannot fork when extending upward).

### 4. Algorithm Blueprint
1. Base case: `u == -1` returns `0`.
2. Compute `lh = dfsHeight(t, t.left[u], best)` and `rh = dfsHeight(t, t.right[u], best)`.
3. Update `if (lh + rh > best) best = lh + rh`.
4. Return `1 + max(lh, rh)`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Top-Down Node-By-Node Height** | $O(n^2)$ worst | $O(h)$ stack | Calls `height()` separately at every node | Easy first draft, but repeated subtree walks |
| **Single-Pass Postorder DFS** | $O(n)$ | $O(h)$ stack | Computes height & updates `best = max(best, lh + rh)` together | Optimal single-pass time without extra arrays |

---

## Step-by-Step Dry-Run Trace (`1(2(4,5), 3)`)

| Postorder Node | `lh` | `rh` | Candidate `lh + rh` | `best` | Returned `1 + max(lh, rh)` |
| :--- | :---: | :---: | :---: | :---: | :---: |
| `4`, `5`, `3` | `0` | `0` | `0` | `0` | `1` |
| `2` | `1` | `1` | `2` | `2` | `2` |
| `1` | `2` | `1` | **`3`** | **`3`** | `3` |

---

## Edge Cases & Common Pitfalls

1. **Path does NOT pass through root:** Updating `best` at every internal node catches paths entirely inside `root->left` or `root->right`.
2. **Edges vs. Nodes:** Diameter counts **edges** (`lh + rh`), not nodes (`lh + rh + 1`). Single-node tree returns `0`.
3. **Empty tree (`root == -1`):** Returns `0`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [04-diameter-of-binary-tree.cpp](04-diameter-of-binary-tree.cpp) — compares `diameterTopDown` ($O(n^2)$) and `diameterBottomUp` ($O(n)$).
- **Pure Raw-Array C++ (Zero STL):** [04-diameter-of-binary-tree-array.cpp](04-diameter-of-binary-tree-array.cpp) — runs both solutions on `RawTree` with `#define MAX_NODES 1024`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ for Single-Pass Postorder DFS (vs. $O(n^2)$ worst-case for Top-Down).
- **Space Complexity:** $O(h)$ call stack.
