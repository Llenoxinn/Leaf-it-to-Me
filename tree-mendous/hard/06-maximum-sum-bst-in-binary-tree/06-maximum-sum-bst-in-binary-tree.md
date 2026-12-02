# 06. Maximum Sum BST in Binary Tree (LeetCode #1373)

- **Difficulty:** Hard
- **Pattern:** Bottom-Up 4-Tuple Postorder DP `(isBST, minVal, maxVal, sum)`
- **Reference:** [LeetCode 1373 — Maximum Sum BST in Binary Tree](https://leetcode.com/problems/maximum-sum-bst-in-binary-tree/)

---

## Problem Statement

Given a binary tree `root` (which may NOT be a BST overall), return the **maximum sum** of all keys of any **subtree** that is also a **Binary Search Tree (BST)**. (An empty BST has sum `0`, so the answer is always `>= 0`.)

### Examples

```text
Example 1:
          1
        /   \
       4     3
      / \   / \
     2   4 2   5
              / \
             4   6
Output: 20   (valid BST subtree rooted at 3: 3 + 2 + 5 + 4 + 6 = 20)

Example 2:
     -4
     / \
   -2  -5
Output: 0    (all subtrees have negative sums, empty BST gives 0)
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Asking for the **best subtree satisfying a structural invariant (BST)** combines subtree validation with aggregate sum maximization $\rightarrow$ **Bottom-Up Multi-Field Postorder DP**.

### 2. Brute Force Bottleneck
Validating `isBST(u)` top-down at every subtree and summing its nodes takes $O(n^2)$ on skewed trees. Computing `{isBST, minVal, maxVal, sum}` bottom-up solves every subtree in $O(1)$ per node $\rightarrow$ $O(n)$ total!

### 3. Data Structure Design
Inside `TreeArena`:
- `SubtreeInfo { bool isBST; int minVal; int maxVal; int sum; }`:
  - Null sentinel (`u == -1`) returns `{true, INT_MAX, INT_MIN, 0}` so any single leaf (`L.maxVal < val && val < R.minVal`) automatically passes!
  - Node `u` forms a valid BST iff `L.isBST && R.isBST && L.maxVal < t.val[u] && t.val[u] < R.minVal`.

### 4. Algorithm Blueprint
1. Initialize `bestSum = 0`.
2. Postorder traverse returning `SubtreeInfo`:
   - If valid BST: `total = val[u] + L.sum + R.sum`, update `bestSum = max(bestSum, total)`, return `{true, min(val[u], L.minVal), max(val[u], R.maxVal), total}`.
   - Otherwise: return `{false, 0, 0, 0}`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Top-Down Validate + Sum Per Subtree** | $O(n^2)$ worst | $O(h)$ stack | Call `isValidBST` + `subtreeSum` at every node | Re-visits subtrees quadratically on skewed chains |
| **Bottom-Up 4-Tuple Postorder DP** | **$O(n)$** | **$O(h)$** stack | Bubble `{isBST, min, max, sum}` up once | Optimal single-pass $O(n)$ time and $O(h)$ stack |

---

## Step-by-Step Dry-Run Trace (`subtree rooted at 3`)

| Postorder Node | `L` | `R` | Valid BST? | Sum | `bestSum` |
| :---: | :--- | :--- | :---: | :---: | :---: |
| `2` | `{T, +inf, -inf, 0}` | `{T, +inf, -inf, 0}` | Yes | `2` | `2` |
| `4`, `6` | null | null | Yes | `4`, `6` | `6` |
| `5` | `4` (`max=4 < 5`) | `6` (`min=6 > 5`) | Yes | `15` | `15` |
| `3` | `2` (`max=2 < 3`) | `5` (`min=4 > 3`) | **Yes** | **`20`** | **`20`** |
| `1` (root) | `4` (`isBST=false`) | `3` | No | — | `20` |

---

## Edge Cases & Common Pitfalls

1. **All-negative nodes:** Empty BST is valid with sum `0`, so initialize `bestSum = 0`.
2. **Duplicate keys (`4` with child `4`):** Strict `<` (`L.maxVal < val && val < R.minVal`) rejects equal keys properly.
3. **Null sentinel min/max values:** Must return `{true, INT_MAX, INT_MIN, 0}` (not `0, 0`!) so negative nodes pass `L.maxVal < val`! *(Careful with `INT_MIN`/`INT_MAX` keys if used — widen to `long long` if keys reach `INT_MIN` or `INT_MAX`, though LC #1373 constrains keys to `[-4*10^4, 4*10^4]`.)*

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [06-maximum-sum-bst-in-binary-tree.cpp](06-maximum-sum-bst-in-binary-tree.cpp) — compares `maxSumBSTTopDown` ($O(n^2)$) and `maxSumBSTBottomUp` ($O(n)$).
- **Pure Raw-Array C++ (Zero STL):** [06-maximum-sum-bst-in-binary-tree-array.cpp](06-maximum-sum-bst-in-binary-tree-array.cpp) — runs both solutions on `RawTree`.

---

## Time & Space Complexity

- **Time Complexity:** **$O(n)$** for Bottom-Up 4-Tuple Postorder DP (vs. $O(n^2)$ worst-case for Top-Down).
- **Space Complexity:** $O(h)$ recursion stack.
