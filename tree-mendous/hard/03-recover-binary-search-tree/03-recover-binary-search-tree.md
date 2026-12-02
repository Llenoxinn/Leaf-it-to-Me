# 03. Recover Binary Search Tree (LeetCode #99)

- **Difficulty:** Hard *(classified Medium on LeetCode; included in Hard playbook for $O(1)$-space Morris recovery)*
- **Pattern:** BST Inorder Inversion Pair Detection / Morris $O(1)$-Space Recovery
- **Reference:** [LeetCode 99 — Recover Binary Search Tree](https://leetcode.com/problems/recover-binary-search-tree/)

---

## Problem Statement

You are given the `root` of a binary search tree (BST) where the values of **exactly two** nodes of the tree were swapped by mistake. Recover the tree **without changing its structure**.

### Examples

```text
Example 1 (Non-Adjacent Inversion):
      3                   2
     / \       ->        / \
    1   4               1   4
       /                   /
      2                   3
Inorder before: [1, 3, 2, 4]  -> swapped (3, 2)
Inorder after:  [1, 2, 3, 4]

Example 2 (Adjacent Inversion):
    1                     3
   /           ->        /
  3                     1
   \                     \
    2                     2
Inorder before: [3, 2, 1] -> inversions: (3 > 2) and (2 > 1) -> swap 3 and 1!
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
A valid BST yields a **strictly sorted** inorder sequence. Swapping two elements creates **either 1 adjacent inversion or 2 separated inversions** in the inorder stream $\rightarrow$ **Inorder Inversion Pair Detection** (and **Morris Traversal** for the $O(1)$-space follow-up!).

### 2. Brute Force Bottleneck
Storing all inorder values in a vector, sorting it, and re-writing values takes $O(n \log n)$ time and $O(n)$ space. Tracking just `prev`, `first`, and `second` during inorder finds both swapped nodes in **$O(n)$ time and $O(1)$ space** (with Morris).

### 3. Data Structure Design
Inside `TreeArena`:
- Track integer indices `prev`, `first`, `second` (initialized to `-1`).
- On every visit to `curr`: if `prev != -1 && t.val[prev] > t.val[curr]`, set `if (first == -1) first = prev;` and always set `second = curr;`!
- **Why that handles BOTH 1- and 2-inversion cases:**
  - If adjacent nodes `(x, y)` swap, one drop `x > y` occurs: `first = x`, `second = y`.
  - If separated nodes `(x, ..., y)` swap, the first drop has `first = x`, and the second drop overwrites `second = y`!

### 4. Algorithm Blueprint
1. Walk inorder (`Recursive DFS` or `Morris O(1)-space`) tracking `(prev, first, second)`.
2. Swap `t.val[first]` and `t.val[second]` at the end.

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Time | Space (Aux) | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive Inorder Inversion Tracking** | $O(n)$ | $O(h)$ call stack | Track `prev`, `first`, `second` recursively | Simple and non-mutating to structure during scan |
| **Morris Inorder Recovery** | $O(n)$ | **$O(1)$** | Temporarily thread predecessors; unthread cleanly | Achieves LeetCode's $O(1)$-space follow-up requirement! |

---

## Step-by-Step Dry-Run Trace (`[3, 1, 4, null, null, 2]`, inorder `[1, 3, 2, 4]`)

| Visit `curr` | `prev` | `val[prev] > val[curr]`? | `first` | `second` |
| :---: | :---: | :--- | :---: | :---: |
| `1` | `-1` | No | `-1` | `-1` |
| `3` | `1` | `1 > 3`? No | `-1` | `-1` |
| `2` | `3` | **`3 > 2`? Yes!** | **`3`** | **`2`** |
| `4` | `2` | `2 > 4`? No | `3` | `2` |
| *Finish* | — | Swap `val[first]=3` and `val[second]=2` | — | `[1, 2, 3, 4]` |

---

## Edge Cases & Common Pitfalls

1. **Adjacent swapped pair:** There is only ONE drop `prev > curr`; `second` MUST be assigned on the first drop (`if (first == -1) first = prev; second = curr;` without `else`!).
2. **Thread restoration in Morris:** Do not break out of Morris early when a second inversion occurs; finish unthreading `t.right[pred] = -1` so the BST structure stays pristine!

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [03-recover-binary-search-tree.cpp](03-recover-binary-search-tree.cpp) — tests both `recoverTreeDFS` and `recoverTreeMorris` on adjacent, non-adjacent, and thread-integrity cases.
- **Pure Raw-Array C++ (Zero STL):** [03-recover-binary-search-tree-array.cpp](03-recover-binary-search-tree-array.cpp) — runs both algorithms on `RawTree`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — single inorder pass.
- **Space Complexity:** $O(h)$ for recursive DFS; **$O(1)$** auxiliary space for Morris recovery.
