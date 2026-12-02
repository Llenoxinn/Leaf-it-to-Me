# 04. Lowest Common Ancestor of a Binary Search Tree (LeetCode #235)

- **Difficulty:** Medium
- **Status:** Solved on LeetCode (`Acetylsphae`)
- **Pattern:** BST Directional Split-Point Walk ($O(h)$ Time, $O(1)$ Space)
- **Reference:** [LeetCode 235 — Lowest Common Ancestor of a Binary Search Tree](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/)

---

## Problem Statement

Given a binary search tree (BST) with unique values, find the **lowest common ancestor (LCA)** node of two given nodes `p` and `q` in the BST (a node can be a descendant of itself).

### Examples

```text
          6
        /   \
       2     8
      / \   / \
     0   4 7   9
        / \
       3   5

Example 1: p = 2, q = 8 -> Output: 6  (split occurs at 6)
Example 2: p = 2, q = 4 -> Output: 2  (2 is an ancestor of 4)
Example 3: p = 3, q = 5 -> Output: 4
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
We want the **LCA** inside a **BST**. Unlike an unordered binary tree (where we must search both branches in $O(n)$), BST ordering lets us eliminate an entire subtree whenever both `p` and `q` fall on the same side of the current node.

### 2. Brute Force Bottleneck
Running the general binary-tree LCA algorithm ignores BST order and explores both left and right subtrees, taking $O(n)$ time even when the answer sits one step down in an $O(h)$ path.

### 3. Data Structure Design
Inside `TreeArena`:
- Every step compares `t.val[p]` and `t.val[q]` against `t.val[curr]`.
- Because we only follow **one** branch per step (no backtracking!), recursion tail-calls collapse directly into a `while` loop using $O(1)$ space.

### 4. Algorithm Blueprint
1. Start at `curr = root`.
2. While `curr != -1`:
   - If `pVal < t.val[curr] && qVal < t.val[curr]`, descend `curr = t.left[curr]`.
   - Else if `pVal > t.val[curr] && qVal > t.val[curr]`, descend `curr = t.right[curr]`.
   - Else `curr` is the split point (or equals one of `p`/`q`), so return `curr`.

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive BST Split-Point DFS** | $O(h)$ | $O(h)$ call stack | Recurse left or right when both keys share side | Clean recursive formulation; uses $O(h)$ stack frames |
| **Iterative BST Split-Point Walk** | $O(h)$ | $O(1)$ | Single `while` loop discarding half-trees | Optimal $O(1)$ space with zero recursion overhead |

---

## Step-by-Step Dry-Run Trace (`p = 3, q = 5`)

| `curr` | `pVal, qVal` vs `val[curr]` | Direction | Reason |
| :---: | :--- | :--- | :--- |
| `6` | `3 < 6` and `5 < 6` | Go left (`2`) | Both targets lie in left subtree |
| `2` | `3 > 2` and `5 > 2` | Go right (`4`) | Both targets lie in right subtree |
| `4` | `3 < 4` and `5 > 4` | **Stop -> Return `4`** | Split point reached! |

---

## Edge Cases & Common Pitfalls

1. **One node equals the ancestor (`p = 2, q = 4`):** Neither `p, q < 2` nor `p, q > 2` holds, so the `else` branch immediately returns `2`.
2. **`p > q` vs `p < q`:** Never assume `p` is smaller than `q`; checking both keys together handles either order automatically.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [04-lowest-common-ancestor-of-bst.cpp](04-lowest-common-ancestor-of-bst.cpp) — tests both `lcaBSTRecursive` and `lcaBSTIterative`.
- **Pure Raw-Array C++ (Zero STL):** [04-lowest-common-ancestor-of-bst-array.cpp](04-lowest-common-ancestor-of-bst-array.cpp) — tests both on `RawTree` with `#define MAX_NODES 1024`.

---

## Time & Space Complexity

- **Time Complexity:** $O(h)$ ($O(\log n)$ balanced, $O(n)$ skewed).
- **Space Complexity:** $O(h)$ for recursive DFS; **$O(1)$** for iterative walk.
