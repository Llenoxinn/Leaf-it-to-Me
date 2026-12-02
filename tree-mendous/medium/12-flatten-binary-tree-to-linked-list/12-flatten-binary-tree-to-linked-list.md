# 12. Flatten Binary Tree to Linked List (LeetCode #114)

- **Difficulty:** Medium
- **Pattern:** Reverse Postorder (`Right -> Left -> Root`) / Morris $O(1)$-Space Rewiring
- **Reference:** [LeetCode 114 — Flatten Binary Tree to Linked List](https://leetcode.com/problems/flatten-binary-tree-to-linked-list/)

---

## Problem Statement

Given the `root` of a binary tree, flatten the tree into a **"linked list"** in place:
- The "linked list" uses the `right` child pointer as `next` and sets every `left` child pointer to null (`-1`).
- The order of nodes must match the **preorder traversal** (`Root -> Left -> Right`) of the binary tree.

### Examples

```text
Input:         1                  Output:  1
              / \                           \
             2   5                           2
            / \   \                           \
           3   4   6                           3
                                                \
                                                 4
                                                  \
                                                   5
                                                    \
                                                     6
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Flattening into **preorder** order in place requires rewiring `t.right[u]` without losing `t.right[u]` before visiting it. Two classic ways solve this cleanly:
1. **Reverse Postorder (`Right -> Left -> Root`):** Visit nodes in exact reverse preorder while maintaining a `prev` head pointer!
2. **Morris-Style In-Place Rewiring ($O(1)$ Space):** At each `curr` that has a left subtree, connect the rightmost node of `curr->left` directly to `curr->right`, then swing `curr->left` over to `curr->right`!

### 2. Brute Force Bottleneck
Collecting all nodes in a `vector<int>` via preorder and relinking them afterwards costs $O(n)$ extra memory. Both Reverse Postorder ($O(h)$ stack) and Morris Rewiring (**$O(1)$ auxiliary space**) relink nodes completely in place!

### 3. Data Structure Design
Inside `TreeArena`:
- **Reverse Postorder:** Tracks `int prev = -1;` by reference across `Right -> Left -> Root`: sets `t.right[u] = prev; t.left[u] = -1; prev = u;`.
- **Morris Rewiring ($O(1)$ Space):** Iterative loop:
  - While `curr != -1`: if `t.left[curr] != -1`, walk `pred = t.left[curr]` to its rightmost node, attach `t.right[pred] = t.right[curr]`, move `t.right[curr] = t.left[curr]`, clear `t.left[curr] = -1`; then advance `curr = t.right[curr]`.

### 4. Algorithm Blueprint (Morris $O(1)$ Space)
1. `curr = root`.
2. While `curr != -1`:
   - If `t.left[curr] != -1`:
     - Find `pred` = rightmost node in `t.left[curr]`.
     - Link `t.right[pred] = t.right[curr]`.
     - Move `t.right[curr] = t.left[curr]` and set `t.left[curr] = -1`.
   - Advance `curr = t.right[curr]`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space (Aux) | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Reverse Postorder (`Right -> Left -> Root`)** | $O(n)$ | $O(h)$ call stack | Prepend each node to `prev` list head | Ultra-clean 6-line recursion; uses $O(h)$ stack |
| **Morris-Style In-Place Rewiring** | **$O(n)$** | **$O(1)$** | Splice left subtree's rightmost tail before `right[curr]` | Optimal $O(1)$ auxiliary space; each edge visited at most twice |

---

## Step-by-Step Dry-Run Trace (`[1, 2(3, 4), 5(null, 6)]` via Morris Rewiring)

| `curr` | `left[curr]` | Rightmost `pred` in `left` | Rewiring Action |
| :---: | :---: | :---: | :--- |
| `1` | `2` | `4` | `right[4] = 5`; `right[1] = 2`; `left[1] = -1` |
| `2` | `3` | `3` | `right[3] = 4`; `right[2] = 3`; `left[2] = -1` |
| `3`, `4`, `5`, `6` | `-1` | — | Already chained along `right`: **`1 -> 2 -> 3 -> 4 -> 5 -> 6`** |

---

## Edge Cases & Common Pitfalls

1. **Forgetting to null out `left[u] = -1`:** Even if `right` pointers form the right chain, leaving `left[u]` dangling violates the linked-list requirement!
2. **Preorder overwriting `right[u]`:** Normal `Root -> Left -> Right` recursion overwrites `right[u]` before recursing into `right[u]` unless you save `oldRight` or use `Right -> Left -> Root`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [12-flatten-binary-tree-to-linked-list.cpp](12-flatten-binary-tree-to-linked-list.cpp) — tests both `flattenReversePostorder` and `flattenMorrisO1`, verifying every `left` link is `-1` and the `right` chain matches preorder.
- **Pure Raw-Array C++ (Zero STL):** [12-flatten-binary-tree-to-linked-list-array.cpp](12-flatten-binary-tree-to-linked-list-array.cpp) — runs both solutions on `RawTree`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — each node and rightmost spine edge is traversed at most twice.
- **Space Complexity:** $O(h)$ stack for Reverse Postorder; **$O(1)$** auxiliary space for Morris Rewiring.
