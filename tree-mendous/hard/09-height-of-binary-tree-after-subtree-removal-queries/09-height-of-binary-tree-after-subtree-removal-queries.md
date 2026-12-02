# 09. Height of Binary Tree After Subtree Removal Queries (LeetCode #2458)

- **Difficulty:** Hard
- **Pattern:** Euler Tour Prefix/Suffix Max Depth / Two-Pass Left-Right Preorder Max-Height Sweep
- **Reference:** [LeetCode 2458 — Height of Binary Tree After Subtree Removal Queries](https://leetcode.com/problems/height-of-binary-tree-after-subtree-removal-queries/)

---

## Problem Statement

You are given the `root` of a binary tree with `n` nodes containing unique values from `1` to `n`, and an array `queries` of size `m`. For each independent query `queries[i]`, remove the subtree rooted at node with value `queries[i]` from the tree (`queries[i] != root.val`), and return the **height of the remaining tree** (edge count from root to deepest surviving leaf).

### Examples

```text
Example 1:
          1
        /   \
       3     4
      /     / \
     2     6   5
                \
                 7
queries = [4] -> removing subtree 4 leaves 1 -> 3 -> 2 -> height = 2.

Example 2:
          5
        /   \
       8     9
      / \   / \
     2   1 3   7
    / \
   4   6
queries = [3, 2, 4, 8] -> Output: [3, 2, 3, 2]
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Re-running DFS per query on $q = 10^4$ queries explodes to $O(n \cdot q)$. Removing a subtree rooted at `u` deletes a **contiguous range** `[tin[u], tout[u]]` in preorder! Everything surviving lies **strictly outside** that subtree — either visited before `u` in left-to-right preorder OR visited before `u` in right-to-left preorder!

### 2. Brute Force Bottleneck
Traversing the tree on every query costs $O(n \cdot q)$. Precomputing `ans[val]` for every node once reduces every query to an **$O(1)$ array lookup** ($O(n + q)$ total!).

### 3. Data Structure Design
- **Approach 1 (Euler Tour + Prefix/Suffix Max Depth):** Flattens nodes into preorder discovery times `1 .. n`, records `[tin[val], tout[val]]` and `depthAtTime[t]`, builds `prefMax` and `sufMax`, and answers query `v` as `max(prefMax[tin[v] - 1], sufMax[tout[v] + 1])`.
- **Approach 2 (Two-Pass Preorder Max-Height Sweep):**
  - Pass 1 (`Root -> Left -> Right`): at node `u`, update `ans[val] = max(ans[val], maxH)`, then `maxH = max(maxH, depth)`.
  - Pass 2 (`Root -> Right -> Left`): reset `maxH = 0`, update `ans[val] = max(ans[val], maxH)`, then `maxH = max(maxH, depth)`.
  - Every surviving node outside subtree `u` was visited before `u` in Pass 1 (if to `u`'s left) or in Pass 2 (if to `u`'s right)!

### 4. Algorithm Blueprint (Two-Pass Preorder Sweep)
1. Compute `maxVal` (or allocate `ans` of size `n + 1`), zero-initialized.
2. Run `sweepLR(t, root, 0, maxH, ans)` with `maxH = 0`.
3. Reset `maxH = 0` and run `sweepRL(t, root, 0, maxH, ans)`.
4. For each `q` in `queries`, append `ans[q]`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Euler Tour + Prefix/Suffix Max** | $O(n + q)$ | $O(n)$ (4 arrays) | Range exclusion `max(pref[tin-1], suf[tout+1])` | Handles arbitrary subtree exclusion directly |
| **Two-Pass L-to-R & R-to-L Sweep** | **$O(n + q)$** | **$O(n)$ (1 array)** | Preorder max height before node from both sides | Half the memory and cleaner code with single `ans[]` array |

---

## Step-by-Step Dry-Run Trace (`[1, 3, 4, 2, null, 6, 5, null, null, null, null, null, 7]`, query `4`)

| Node (`depth`) | Pass 1 (`LR`) `ans[val]` before update | Pass 1 `maxH` after | Pass 2 (`RL`) `ans[val]` before update | Final `ans[val]` |
| :---: | :---: | :---: | :---: | :---: |
| `1 (0)` | `0` | `0` | `0` | `0` |
| `3 (1)` | `0` | `1` | `3` (from `7`) | `3` |
| `2 (2)` | `1` | `2` | `3` (from `7`) | `3` |
| **`4 (1)`** | **`2`** (from `2`) | `2` | `0` (from `1`) | **`2`** |

---

## Edge Cases & Common Pitfalls

1. **Updating `maxH` BEFORE recording `ans[val]`:** If `maxH` is updated before reading it at `u`, `u` could count its own depth (`maxH = max(maxH, depth)` MUST come AFTER `ans[val] = max(ans[val], maxH)`!).
2. **Height convention:** Root is at depth `0` (edge count), NOT `1`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [09-height-of-binary-tree-after-subtree-removal-queries.cpp](09-height-of-binary-tree-after-subtree-removal-queries.cpp) — tests both `treeQueriesEuler` and `treeQueriesTwoPass` on Example 1 and Example 2.
- **Pure Raw-Array C++ (Zero STL):** [09-height-of-binary-tree-after-subtree-removal-queries-array.cpp](09-height-of-binary-tree-after-subtree-removal-queries-array.cpp) — runs both solutions on `RawTree` and fixed arrays (`#define MAX_NODES 512`).

---

## Time & Space Complexity

- **Time Complexity:** **$O(n + q)$** — linear preprocessing + $O(1)$ per query.
- **Space Complexity:** $O(n)$ for depth/answer tables + $O(h)$ recursion stack.
