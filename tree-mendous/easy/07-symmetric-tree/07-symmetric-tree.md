# 07. Symmetric Tree (LeetCode #101)

- **Difficulty:** Easy
- **Pattern:** Mirrored Dual-Subtree DFS / Iterative Mirror Queue BFS
- **Reference:** [LeetCode 101 — Symmetric Tree](https://leetcode.com/problems/symmetric-tree/)

---

## Problem Statement

Given the `root` of a binary tree, check whether it is a **mirror of itself** (symmetric around its vertical center).

### Examples

```text
Example 1 (Symmetric):        Example 2 (Not Symmetric):
        1                               1
      /   \                           /   \
     2     2                         2     2
    / \   / \                         \     \
   3   4 4   3                         3     3
Output: true                    Output: false
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Mirror symmetry is `SameTree` with flipped child pairings: the left child of the left subtree must mirror the right child of the right subtree, and vice versa. That gives **Mirrored Dual-Subtree DFS** or **Iterative Mirror Queue BFS**.

### 2. Brute Force Bottleneck
Comparing left-to-right BFS level strings with reversed level strings requires storing null placeholders per level, whereas paired traversal compares mirrored nodes in lockstep and exits early on the first asymmetry.

### 3. Data Structure Design
Inside `TreeArena`:
- `isMirror(t, a, b)` checks outer pair `(t.left[a], t.right[b])` and inner pair `(t.right[a], t.left[b])`.
- Iterative BFS pushes `MirrorPair { a, b }` into a queue and enqueues the same outer and inner pairs.

### 4. Algorithm Blueprint
1. Empty tree (`root == -1`) is symmetric (`true`).
2. Seed with pair `(t.left[root], t.right[root])`.
3. For each pair `(a, b)`:
   - Both `-1` $\rightarrow$ match (`continue`/`true`).
   - One `-1` or `t.val[a] != t.val[b]` $\rightarrow$ `false`.
   - Recurse/enqueue `(t.left[a], t.right[b])` and `(t.right[a], t.left[b])`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive Mirror DFS** | $O(n)$ | $O(h)$ stack | Compare `(a.left, b.right)` & `(a.right, b.left)` | Simplest implementation with early exit |
| **Iterative Mirror-Pair BFS** | $O(n)$ | $O(w) \le O(n)$ queue | Queue of `{a, b}` mirror pairs | Avoids call-stack overflow on deep skewed trees |

---

## Step-by-Step Dry-Run Trace (`[1, 2, 2, 3, 4, 4, 3]`)

| Pair `(a, b)` | Check | Next Pairs Pushed |
| :---: | :--- | :--- |
| `(left[1]=2, right[1]=2)` | `2 == 2` | `(3, 3)` outer, `(4, 4)` inner |
| `(3, 3)` | `3 == 3`, children all `-1` | `(-1, -1)` |
| `(4, 4)` | `4 == 4`, children all `-1` | `(-1, -1)` |
| Queue empty | All mirrored | **`true`** |

---

## Edge Cases & Common Pitfalls

1. **Inorder symmetry trap:** `[1, 2, 2, null, 3, null, 3]` has symmetric values level-by-level (`[2, 2]`, `[3, 3]`) if nulls are dropped, and palindrome-like traversals can fool naive checks. Paired mirror traversal catches structural shifts immediately.
2. **Empty or single-node tree:** Both are trivially symmetric (`true`).

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [07-symmetric-tree.cpp](07-symmetric-tree.cpp) — tests both `isSymmetricDFS` and `isSymmetricBFS`.
- **Pure Raw-Array C++ (Zero STL):** [07-symmetric-tree-array.cpp](07-symmetric-tree-array.cpp) — uses `RawTree` and a raw pair queue with `#define MAX_NODES 1024`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — visits each symmetric pair at most once.
- **Space Complexity:** $O(h)$ for DFS; $O(w)$ for BFS.
