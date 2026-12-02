# 10. Merge BSTs to Create Single BST (LeetCode #1932)

- **Difficulty:** Hard
- **Pattern:** Root/Leaf Degree Analysis + Custom Hash Lookup + Single-Pass `(lo, hi)` Merge Validation
- **Reference:** [LeetCode 1932 — Merge BSTs to Create Single BST](https://leetcode.com/problems/merge-bsts-to-create-single-bst/)

---

## Problem Statement

You are given `n` small BSTs (`trees`), each having at most 3 nodes (`root`, optional left leaf, optional right leaf), where all **root values are distinct**. You can merge tree `j` into a **leaf** of tree `i` if the leaf's value equals `trees[j].val`, repeating `n - 1` times until only one valid BST remains. Return the root of the single valid BST if possible, or `-1` / `null` otherwise.

### Examples

```text
Example 1:
trees = [ [2, 1], [3, 2, 5], [5, 4] ]
Main root = 3 (only root not appearing as any leaf!)
Attach [2, 1] at leaf 2, [5, 4] at leaf 5 -> [3, 2, 5, 1, null, 4] -> Valid BST!

Example 2 (BST Bounds Violation!):
trees = [ [5, 3, 8], [3, 2, 6] ]
Attaching [3, 2, 6] at leaf 3 puts 6 inside left subtree of 5 (6 > 5!) -> Output: -1 (null)

Example 3 (Cycle / Unmerged):
trees = [ [5, 4], [3] ] -> disjoint components -> Output: -1
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Every root value is unique, and each non-main tree must attach at a leaf of matching value. That implies:
1. The final tree's **overall root** MUST be the unique root value that **never appears as any leaf**!
2. Merging a subtree into a leaf must preserve strict BST ancestor bounds `(lo, hi)` AND consume **all `n` trees** (no disconnected cycles left unmerged!).

### 2. Brute Force Bottleneck
Linearly scanning all `n` trees on every leaf merge takes $O(n^2)$. Storing roots and leaf occurrences in a custom open-addressing hash table runs the entire candidate selection, merge, and validation in a **single $O(n)$ DFS pass** with zero `unordered_map`!

### 3. Data Structure Design
Inside `TreeArena`:
- **Approach 1 (Naive Linear-Scan Merge):** Finds candidate root via $O(n^2)$ leaf-vs-root check, merges linearly over `roots[]`, then verifies `isValidBST` + `mergedCount == m`.
- **Approach 2 (Custom Open-Addressing Hash Table + Single-Pass `(lo, hi)` Merge DFS):**
  - `IntMap` maps `val -> slotIndex` (stores `rootNodeIdx` and `used` boolean).
  - `leafSet` tracks every leaf value seen across all small trees.
  - Find the unique root not in `leafSet`.
  - Run `mergeAndValidate(t, u, lo, hi, ...)`: at a leaf `u`, if `u` matches an unused root `subRoot`, splice `t.left[subRoot]` & `t.right[subRoot]` onto `u`, mark `used`, increment `mergedCount`, and immediately enforce `(lo, hi)` while recursing!

### 4. Algorithm Blueprint
1. If only 1 tree exists, verify it is a valid BST and return `roots[0]`.
2. Index all `roots[i]` and record all leaf values.
3. Find the single root `mainRoot` absent from `leafSet` (if `0` or `>= 2` found, return `-1`).
4. Mark `mainRoot` used (`mergedCount = 1`) and run `mergeAndValidate(t, mainRoot, LLONG_MIN, LLONG_MAX)`.
5. Return `mainRoot` iff `mergeAndValidate` returns `true` **and** `mergedCount == (int)roots.size()`; else `-1`.

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Linear Root-Scan Merge + Post-Check** | $O(n^2)$ | $O(n)$ | Scan `roots[]` on each leaf merge, then validate BST | Simple without hash table; quadratic when $n$ reaches $5 \times 10^4$ |
| **Open-Addressing Hash + Single-Pass Merge DFS** | **$O(n)$** | $O(n)$ | $O(1)$ root lookup + simultaneous `(lo, hi)` validation | Optimal linear time with zero STL `unordered_map` |

---

## Step-by-Step Dry-Run Trace (`[[5, 3, 8], [3, 2, 6]]`)

| Step | Node | `(lo, hi)` | Action | Result |
| :---: | :---: | :---: | :--- | :--- |
| 1 | Candidate | — | `5` not in leaves `{3, 8, 2, 6}` $\rightarrow$ `mainRoot = 5` | `mergedCount = 1` |
| 2 | `5` | `(-inf, +inf)` | Recurse left `(3, -inf, 5)` | Valid so far |
| 3 | `3` | `(-inf, 5)` | Leaf `3` matches root `[3, 2, 6]` $\rightarrow$ attach `left=2, right=6` | `mergedCount = 2` |
| 4 | `6` | `(3, 5)` | **`6 >= 5` violates `hi = 5`!** | **Return `-1` (invalid!)** |

---

## Edge Cases & Common Pitfalls

1. **Checking leaf-to-root matching without checking `(lo, hi)`:** Accepts invalid BSTs like `[[5, 3, 8], [3, 2, 6]]` where `6` lands inside `5`'s left subtree!
2. **Disconnected trees or cycles (`[[2, 1], [3, 4], [4, 3]]`):** Even if `2` is a valid standalone BST, checking `mergedCount == roots.size()` catches unused trees or cyclic attachments.
3. **Never reuse `mainRoot` onto a leaf (`sub != mainRoot`):** A tree cannot merge into itself.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [10-merge-bsts-to-create-single-bst.cpp](10-merge-bsts-to-create-single-bst.cpp) — tests both `canMergeLinear` and `canMergeHash` on valid merges, BST violation traps, and cycle/disconnected cases.
- **Pure Raw-Array C++ (Zero STL):** [10-merge-bsts-to-create-single-bst-array.cpp](10-merge-bsts-to-create-single-bst-array.cpp) — runs both solutions on `RawTree` and a fixed open-addressing hash table (`#define HASH_CAP 1024`).

---

## Time & Space Complexity

- **Time Complexity:** **$O(n)$** average/expected for Hash + Single-Pass Merge ($O(n^2)$ for Linear Scan).
- **Space Complexity:** $O(n)$ for root/leaf tables and recursion stack.
