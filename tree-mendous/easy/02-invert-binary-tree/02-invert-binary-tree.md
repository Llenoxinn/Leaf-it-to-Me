# 02. Invert Binary Tree (LeetCode #226)

- **Difficulty:** Easy
- **Pattern:** Top-Down Preorder DFS / Iterative BFS Subtree Swap
- **Reference:** [LeetCode 226 — Invert Binary Tree](https://leetcode.com/problems/invert-binary-tree/)

---

## Problem Statement

Given the `root` of a binary tree, invert (mirror) the tree by swapping every node's left and right subtrees, and return its root.

### Examples

```text
Example 1:
Before:          4                  After:           4
               /   \                               /   \
              2     7                             7     2
             / \   / \                           / \   / \
            1   3 6   9                         9   6 3   1

Example 2:
Before:    2          After:    2
          / \                  / \
         1   3                3   1

Example 3:
Input:  root = []
Output: []
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Mirroring a tree means applying the exact same local operation (`swap(left[u], right[u])`) to every internal/leaf node. Siblings do not interact, so **Preorder DFS**, **Postorder DFS**, or **BFS** all cleanly visit every node once.

### 2. Brute Force Bottleneck
Building a brand-new mirrored tree allocates $O(n)$ fresh nodes when the problem explicitly permits modifying links in place. Swapping child indices/pointers in place uses $O(1)$ extra node allocations.

### 3. Data Structure Design
Inside `TreeArena`:
- Swapping `t.left[u]` and `t.right[u]` swaps entire subtrees in $O(1)$.
- For iterative BFS, a FIFO queue of integer node indices avoids recursion stack frames on tall skewed trees.

### 4. Algorithm Blueprint
1. **DFS:** Base case `u == -1` returns `-1`. Swap `t.left[u]` and `t.right[u]`, then recurse on `t.left[u]` and `t.right[u]`. *(Never swap in-between left and right recursion in inorder order—you would invert the same child twice!)*
2. **BFS:** Push `root` into queue `q`. While `!q.empty()`, pop `curr`, swap `t.left[curr]` and `t.right[curr]`, and push non-`-1` children.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive Preorder DFS** | $O(n)$ | $O(h)$ call stack | Swap children then recurse both sides | Minimal code; uses $O(n)$ call stack if skewed |
| **Iterative Level-Order BFS** | $O(n)$ | $O(w) \le O(n)$ queue | Queue nodes and swap children in place | Stack-safe on skewed trees; wider queue on full trees |

Both solutions run in optimal $\Theta(n)$ time because every node's two child slots must be swapped once.

---

## Step-by-Step Dry-Run Trace (`4(2(1,3), 7(6,9))`)

| Visit (Preorder) | Action | Resulting Children |
| :---: | :--- | :--- |
| `4` | Swap `2` and `7` | `left[4] = 7`, `right[4] = 2` |
| `7` | Swap `6` and `9` | `left[7] = 9`, `right[7] = 6` |
| `9`, `6` | Swap `-1` and `-1` | Leaves unchanged |
| `2` | Swap `1` and `3` | `left[2] = 3`, `right[2] = 1` |

---

## Edge Cases & Common Pitfalls

1. **Inorder Trap:** Calling `invert(left)`, swapping `left`/`right`, then calling `invert(right)` re-inverts the original left subtree and misses the original right subtree! Always swap before both calls (preorder) or after both calls (postorder).
2. **Empty tree (`root == -1`):** Both DFS and BFS immediately return `-1`.
3. **Asymmetric / one-child nodes:** Swapping a valid child with `-1` naturally flips left-only into right-only.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [02-invert-binary-tree.cpp](02-invert-binary-tree.cpp) — tests both `invertTreeDFS` and `invertTreeBFS` on symmetric, asymmetric, single-node, and empty trees.
- **Pure Raw-Array C++ (Zero STL):** [02-invert-binary-tree-array.cpp](02-invert-binary-tree-array.cpp) — fixed `RawTree` and circular `RawQueue` with `#define MAX_NODES 1024`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — each node's children are swapped once.
- **Space Complexity:** $O(h)$ auxiliary stack space for DFS; $O(w)$ queue space for BFS.
