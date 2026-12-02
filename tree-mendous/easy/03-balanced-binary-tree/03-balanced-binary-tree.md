# 03. Balanced Binary Tree (LeetCode #110)

- **Difficulty:** Easy
- **Pattern:** Bottom-Up Postorder DFS with `-1` Unbalanced Sentinel (Direct AVL Invariant!)
- **Reference:** [LeetCode 110 — Balanced Binary Tree](https://leetcode.com/problems/balanced-binary-tree/)

---

## Problem Statement

Given a binary tree, determine if it is **height-balanced**: for **every** node in the tree, the heights of its left and right subtrees differ by **at most 1** (the exact AVL tree balance condition).

### Examples

```text
Balanced:       3              Unbalanced:        1
               / \                               / \
              9  20                             2   2
                /  \                           / \
               15   7                         3   3
Output: true                                 / \
                                            4   4
                               Output: false (node 1 has lh=3, rh=1)
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Checking a structural property (`|height(L) - height(R)| <= 1`) across **every** node depends directly on subtree heights. Asking for heights of subtrees at every vertex is the signature of **Bottom-Up Postorder DFS**.

### 2. Brute Force Bottleneck
A naive top-down check calls `height(t.left[u])` and `height(t.right[u])` at every node `u` and then recurses on both children. On a skewed chain of $n$ nodes, height recomputation performs $O(n + (n-1) + \dots + 1) = O(n^2)$ work.

### 3. Data Structure Design
Using `TreeArena`, encode both the balance boolean and the subtree height into **one** integer return value `checkHeight(t, u)`:
- `>= 0` means the subtree is balanced and equals its height.
- `-1` acts as an unbalanced sentinel that short-circuits upward immediately.

### 4. Algorithm Blueprint
1. Base case: `u == -1` returns `0`.
2. Recurse `lh = checkHeight(t, t.left[u])`. If `lh == -1`, immediately return `-1`.
3. Recurse `rh = checkHeight(t, t.right[u])`. If `rh == -1`, immediately return `-1`.
4. If `abs(lh - rh) > 1`, return `-1`.
5. Otherwise return `1 + max(lh, rh)`. Root is balanced iff `checkHeight(t, root) != -1`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Top-Down Height Recomputation** | $O(n^2)$ worst / $O(n \log n)$ avg | $O(h)$ stack | Separate `height()` + `isBalanced()` per node | Intuitive translation of definition, but wastes work re-traversing subtrees |
| **Bottom-Up `-1` Sentinel DFS** | $O(n)$ | $O(h)$ stack | Single postorder returning height or `-1` | Optimal linear time with early short-circuiting on first violation |

---

## Step-by-Step Dry-Run Trace (Unbalanced Example)

| Postorder Node | `lh` | `rh` | `|lh - rh|` | Returned |
| :--- | :---: | :---: | :---: | :---: |
| `4` (leaves) | `0` | `0` | `0` | `1` |
| `3` (left) | `1` | `1` | `0` | `2` |
| `2` (left) | `2` | `1` | `1` | `3` |
| `2` (right) | `0` | `0` | `0` | `1` |
| `1` (root) | `3` | `1` | **`2 > 1`** | **`-1` (false!)** |

---

## Edge Cases & Common Pitfalls

1. **Empty tree (`root == -1`):** Balanced by definition $\rightarrow$ `true`.
2. **Balanced at root, unbalanced deep inside:** Checking only `abs(height(left) - height(right)) <= 1` at the root fails when subtrees hide an internal imbalance; `-1` propagation catches any deep violation.
3. **Forgetting early return after `lh == -1`:** Even without short-circuiting `rh`, `lh == -1` must not be subtracted normally (`abs(-1 - 0)` looks balanced!). Always check `lh == -1` and `rh == -1` first.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [03-balanced-binary-tree.cpp](03-balanced-binary-tree.cpp) — compares `isBalancedTopDown` ($O(n^2)$) and `isBalancedBottomUp` ($O(n)$).
- **Pure Raw-Array C++ (Zero STL):** [03-balanced-binary-tree-array.cpp](03-balanced-binary-tree-array.cpp) — runs both solutions on `RawTree` using `#define MAX_NODES 1024`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ for Bottom-Up Sentinel DFS (vs. $O(n^2)$ worst-case for Top-Down).
- **Space Complexity:** $O(h)$ recursion stack.
