# 09. Binary Tree Zigzag Level Order Traversal (LeetCode #103)

- **Difficulty:** Medium
- **Pattern:** Queue BFS with Alternating Direct Index Placement
- **Reference:** [LeetCode 103 — Binary Tree Zigzag Level Order Traversal](https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/)

---

## Problem Statement

Given the `root` of a binary tree, return the **zigzag level order traversal** of its nodes' values (i.e., from left to right on level 0, then right to left on level 1, alternating each level).

### Examples

```text
Example 1:
        3
       / \
      9  20
        /  \
       15   7
Output: [[3], [20, 9], [15, 7]]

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
Grouping nodes level-by-level with **alternating direction** on even vs. odd depths points directly to standard **Level-Order BFS** where odd-indexed layers reverse their output order — or even cleaner, **pre-sizing `layer(levelSize)` and writing directly at `idx = leftToRight ? i : levelSize - 1 - i`!**

### 2. Brute Force Bottleneck
Calling `reverse()` after building odd layers performs a second linear pass over every odd layer. Direct index placement (`layer[leftToRight ? i : levelSize - 1 - i]`) writes each value directly into its final slot on the first pass! *(Also never change the order children enter the queue—always push left then right so the queue invariant stays uniform.)*

### 3. Data Structure Design
Inside `TreeArena`:
- `queue<int>` always processes nodes left-to-right per wave (`t.left[curr]` then `t.right[curr]`).
- A boolean `leftToRight` flips (`!leftToRight`) after every completed level.

### 4. Algorithm Blueprint (Direct Placement)
1. If `root == -1`, return empty result.
2. Push `root`, set `leftToRight = true`.
3. For each wave of `levelSize = q.size()`:
   - Pre-allocate `layer(levelSize)`.
   - For `i = 0 .. levelSize - 1`: pop `curr`, set `pos = leftToRight ? i : (levelSize - 1 - i)`, assign `layer[pos] = t.val[curr]`, push left then right non-`-1` children.
   - Flip `leftToRight = !leftToRight`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **BFS + Post-Level Reversal** | $O(n)$ | $O(w)$ queue | Append left-to-right, then reverse odd layers | Two passes over odd-depth arrays |
| **BFS Direct Index Placement** | **$O(n)$** | $O(w)$ queue | Write directly to `levelSize - 1 - i` on odd levels | Single pass per node with zero reversal passes |

---

## Step-by-Step Dry-Run Trace (`[3, 9, 20, null, null, 15, 7]`)

| Depth | `leftToRight` | Popped Order | Target Index `pos` | Resulting `layer` |
| :---: | :---: | :--- | :--- | :--- |
| `0` | `true` | `3` | `0` | `[3]` |
| `1` | `false` | `9`, `20` | `1` (`9`), `0` (`20`) | **`[20, 9]`** |
| `2` | `true` | `15`, `7` | `0` (`15`), `1` (`7`) | `[15, 7]` |

---

## Edge Cases & Common Pitfalls

1. **Pushing right-before-left into queue on odd levels:** Mixing child push order breaks grandchildren order on level `d + 2`! Always enqueue children left-to-right and only flip **output placement**.
2. **Empty tree:** Returns `[]`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [09-binary-tree-zigzag-level-order-traversal.cpp](09-binary-tree-zigzag-level-order-traversal.cpp) — tests both `zigzagReverseBFS` and `zigzagDirectBFS`.
- **Pure Raw-Array C++ (Zero STL):** [09-binary-tree-zigzag-level-order-traversal-array.cpp](09-binary-tree-zigzag-level-order-traversal-array.cpp) — runs both solutions on `RawTree` and circular `RawQueue`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — every node visited once.
- **Space Complexity:** $O(w)$ queue space + $O(n)$ output storage.
