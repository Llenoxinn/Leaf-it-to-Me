# 02. Validate Binary Search Tree (LeetCode #98)

- **Difficulty:** Medium
- **Status:** Solved on LeetCode (`Acetylsphae`)
- **Pattern:** Top-Down `(lo, hi)` Range Propagation / Morris $O(1)$-Space Inorder
- **Reference:** [LeetCode 98 — Validate Binary Search Tree](https://leetcode.com/problems/validate-binary-search-tree/)

---

## Problem Statement

Given the `root` of a binary tree, determine if it is a **valid binary search tree (BST)**:
- Every node in the left subtree of a node has a key **strictly less** than the node's key.
- Every node in the right subtree of a node has a key **strictly greater** than the node's key.
- Both left and right subtrees must also be valid BSTs.

### Examples

```text
Example 1 (Valid):          Example 2 (Trap! Invalid):
       5                             5
      / \                           / \
     1   7                         1   6
        / \                           / \
       6   8                         4   7
Output: true                Output: false (4 < 5, even though 4 < 6!)
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
A BST constraint applies to **entire subtrees**, not just immediate parent-child pairs $\rightarrow$ pass ancestor boundaries `(lo, hi)` top-down, OR check the global BST invariant: **inorder traversal must be strictly increasing**.

### 2. Brute Force Bottleneck
Calling `maxVal(left) < val[u] < minVal(right)` separately at every node takes $O(n^2)$ on skewed trees. Carrying `(lo, hi)` downward (or running one inorder sweep) solves it in $O(n)$.

### 3. Data Structure Design
Inside `TreeArena`:
- **Bounded DFS:** Propagates `long long lo, long long hi` initialized to `(LLONG_MIN, LLONG_MAX)` so `INT_MIN` and `INT_MAX` nodes pass safely.
- **Morris Inorder:** Uses temporary inorder predecessor links (`t.right[pred] = curr`) to walk inorder in $O(1)$ extra space, never returning early while a thread is active so the tree is always restored cleanly.

### 4. Algorithm Blueprint
- **Top-Down `(lo, hi)` DFS:**
  1. If `u == -1`, return `true`.
  2. If `t.val[u] <= lo || t.val[u] >= hi`, return `false`.
  3. Recurse left with `(lo, t.val[u])` and right with `(t.val[u], hi)`.
- **Morris Inorder ($O(1)$ Space):**
  1. Walk Morris inorder checking `if (hasPrev && t.val[curr] <= prevVal) valid = false;` at each visit.
  2. Complete the traversal to restore every modified `t.right[pred]` back to `-1`, then return `valid`.

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Top-Down `(lo, hi)` Bounded DFS** | $O(n)$ | $O(h)$ call stack | Narrow `(lo, val)` / `(val, hi)` bounds | Can short-circuit immediately on failure |
| **Morris Inorder Check** | $O(n)$ | $O(1)$ auxiliary | Thread inorder predecessors temporarily | Optimal $O(1)$ auxiliary space; must complete loop to restore threads |

---

## Step-by-Step Dry-Run Trace (`trap = 5(1, 6(4, 7))`)

| Node | Bounds `(lo, hi)` | Condition Check | Result |
| :---: | :---: | :--- | :---: |
| `5` | `(-inf, +inf)` | `5` inside `(-inf, +inf)` | Continue |
| `1` | `(-inf, 5)` | `1` inside `(-inf, 5)` | `true` |
| `6` | `(5, +inf)` | `6` inside `(5, +inf)` | Continue |
| `4` | `(5, 6)` | **`4 <= 5` violates `lo`!** | **`false`** |

---

## Edge Cases & Common Pitfalls

1. **Checking only immediate children (`left < root < right`):** Fails on `5 -> right(6) -> left(4)` because `4 < 6` locally but `4 < 5` violates ancestor `5`.
2. **Equal values (`val == prevVal`):** BSTs require **strict** inequality (`<`), so duplicate keys are invalid.
3. **`INT_MIN` / `INT_MAX` nodes:** Using `int` sentinels causes false negatives when root equals `INT_MIN` or `INT_MAX`; use `long long` (`LLONG_MIN`, `LLONG_MAX`) or node-index tracking (`prevIdx != -1`).
4. **Corrupted tree in Morris early exit:** Never `return false` mid-Morris loop before unthreading `t.right[pred] = -1`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [02-validate-binary-search-tree.cpp](02-validate-binary-search-tree.cpp) — tests both `isValidBSTBounded` and `isValidBSTMorris` (and asserts Morris leaves the tree intact).
- **Pure Raw-Array C++ (Zero STL):** [02-validate-binary-search-tree-array.cpp](02-validate-binary-search-tree-array.cpp) — implements both bounded DFS and Morris $O(1)$-space validation on `RawTree`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — each node visited at most twice in Morris, once in DFS.
- **Space Complexity:** $O(h)$ stack for Bounded DFS; **$O(1)$** auxiliary space for Morris Inorder.
