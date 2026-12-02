# 08. Lowest Common Ancestor of a Binary Tree (LeetCode #236)

- **Difficulty:** Medium
- **Pattern:** Bottom-Up Postorder Signal Bubbling / Root-to-Node Path Prefix Match
- **Reference:** [LeetCode 236 — Lowest Common Ancestor of a Binary Tree](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/)

---

## Problem Statement

Given a binary tree (NOT necessarily a BST!), find the **lowest common ancestor (LCA)** of two given nodes `p` and `q` in the tree.

### Examples

```text
          3
        /   \
       5     1
      / \   / \
     6   2 0   8
        / \
       7   4

Example 1: p = 5, q = 1 -> Output: 3
Example 2: p = 5, q = 4 -> Output: 5  (node can be an ancestor of itself)
Example 3: p = 6, q = 4 -> Output: 5
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Because values are **not** BST-ordered, we cannot prune left or right branches using `<` or `>`. Either we record the full root-to-node paths to `p` and `q` and take the last matching ancestor, or we bubble signals up from leaves via **Bottom-Up Postorder DFS** in a single pass.

### 2. Brute Force Bottleneck
Storing explicit `pathP` and `pathQ` arrays allocates two extra $O(h)$ lists and performs two separate searches plus a prefix scan. Postorder signal bubbling finds the LCA in **one** traversal with zero extra vectors.

### 3. Data Structure Design
Inside `TreeArena`:
- **Approach 1 (Path Recording + Prefix Match):** Backtracks a `path` vector for `p` and `q`, then walks forward until `pathP[i] != pathQ[i]`.
- **Approach 2 (Single-Pass Postorder Signal Bubbling):** Each node returns `-1` if neither `p` nor `q` lies inside its subtree, `p`/`q` if found, or the split node where both `leftRes != -1` and `rightRes != -1` meet!

### 4. Algorithm Blueprint (Postorder Bubbling)
1. If `u == -1 || u == p || u == q`, return `u`.
2. Compute `leftRes = lca(t, t.left[u], p, q)` and `rightRes = lca(t, t.right[u], p, q)`.
3. If `leftRes != -1 && rightRes != -1`, `p` and `q` split across `u` $\rightarrow$ return `u`.
4. Otherwise return whichever of `leftRes` or `rightRes` is not `-1` (or `-1` if neither found).

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Root-to-Node Path Recording** | $O(n)$ | $O(h)$ stack + path vectors | Record paths to `p` and `q`; find last common prefix | Easy to debug & handles missing nodes explicitly, slightly more memory |
| **Single-Pass Postorder Signal Bubbling** | **$O(n)$** | **$O(h)$** call stack only | Return `u` on match; split if both children non-`-1` | Optimal single pass with minimal auxiliary memory |

---

## Step-by-Step Dry-Run Trace (`p = 6, q = 4`)

| Postorder Node | `leftRes` | `rightRes` | Returned | Reason |
| :---: | :---: | :---: | :---: | :--- |
| `6` | *(base)* | *(base)* | `6` | `u == p` |
| `4` | *(base)* | *(base)* | `4` | `u == q` |
| `2` | `-1` (`7`) | `4` (`4`) | `4` | Propagate non-null side |
| `5` | `6` | `4` | **`5`** | Both sides non-`-1` $\rightarrow$ **split point!** |
| `3` | `5` | `-1` (`1`) | **`5`** | Propagate `5` upward |

---

## Edge Cases & Common Pitfalls

1. **Descendant case (`p = 5, q = 4`):** Returning `u` immediately when `u == p` handles this cleanly because `q` lives inside `5`'s subtree, so `3`'s right side returns `-1`, bubbling `5` straight up as the LCA! *(Assumes both `p` and `q` exist in the tree.)*
2. **Single-node / identical targets (`p == q`):** Immediately returns `p`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [08-lowest-common-ancestor-of-binary-tree.cpp](08-lowest-common-ancestor-of-binary-tree.cpp) — tests both `lcaPathMatch` and `lcaPostorder`.
- **Pure Raw-Array C++ (Zero STL):** [08-lowest-common-ancestor-of-binary-tree-array.cpp](08-lowest-common-ancestor-of-binary-tree-array.cpp) — uses `RawTree` and fixed-size path arrays for both algorithms.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — single DFS pass (assuming both nodes exist).
- **Space Complexity:** $O(h)$ recursion stack.
