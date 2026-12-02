# 03. Kth Smallest Element in a BST (LeetCode #230)

- **Difficulty:** Medium
- **Status:** Solved on LeetCode (`Acetylsphae`)
- **Pattern:** Iterative Inorder Stack Early-Stop / Morris $O(1)$-Space Inorder
- **Reference:** [LeetCode 230 — Kth Smallest Element in a BST](https://leetcode.com/problems/kth-smallest-element-in-a-bst/)

---

## Problem Statement

Given the `root` of a binary search tree and an integer `k` (1-indexed), return the **`k`th smallest** value among all the values of the nodes in the tree.

### Examples

```text
Example 1:
        5
       / \
      3   6
     / \
    2   4
   /
  1
k = 3 -> Output: 3   (inorder: 1, 2, [3], 4, 5, 6)

Example 2:
    3
   / \
  1   4
   \
    2
k = 1 -> Output: 1
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Asking for **"k-th smallest"** in a **BST** exploits the core BST invariant: an inorder traversal visits nodes in strictly ascending sorted order $\rightarrow$ **Iterative Inorder Early-Stop** or **Morris Inorder**.

### 2. Brute Force Bottleneck
Collecting all $n$ elements into an inorder array wastes $O(n)$ time and $O(n)$ space even when $k = 1$. Stopping at the $k$-th inorder pop cuts time to $O(h + k)$ and stack space to $O(h)$ (or $O(1)$ auxiliary space with Morris).

### 3. Data Structure Design
Inside `TreeArena`:
- **Iterative Inorder Stack:** Maintains explicit spine stack so it pops immediately on the $k$-th element.
- **Morris Inorder:** Links inorder predecessors temporarily to climb without a stack ($O(1)$ space). Completes all threading cleanups before returning `ans` so the tree remains intact!

### 4. Algorithm Blueprint
- **Stack Early-Stop:**
  1. Push left spine while `curr != -1`.
  2. Pop `curr`, decrement `k`. If `k == 0`, return `t.val[curr]`.
  3. Advance `curr = t.right[curr]`.
- **Morris Counter ($O(1)$ Space):**
  1. Walk Morris inorder, decrementing `rem` on each visit; when `rem == 0`, record `ans = t.val[curr]`.
  2. Continue loop until `curr == -1` so every temporary `t.right[pred]` link is reset to `-1`.

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Iterative Inorder Stack** | $O(h + k)$ | $O(h)$ stack | Push left spine, early-exit at $k$ | Stops immediately at the $k$-th element without visiting the rest of the tree |
| **Morris Inorder Counter** | $O(n)$ | $O(1)$ auxiliary | Thread predecessors, unwind cleanly | Zero stack memory; visits remaining nodes only to restore threads safely |

*(Follow-up note: If the BST changes frequently with inserts/deletes and queries, augment each node with `subtreeSize` for $O(h)$ selection — covered in `cmsc123/implementation/03`.)*

---

## Step-by-Step Dry-Run Trace (`k = 3` on `[5, 3, 6, 2, 4, null, null, 1]`)

| Step | Stack (bottom -> top) | Popped Node | `k` Left | Action |
| :---: | :--- | :---: | :---: | :--- |
| 1 | `[5, 3, 2, 1]` | `1` | `2` | `curr = right[1] (-1)` |
| 2 | `[5, 3, 2]` | `2` | `1` | `curr = right[2] (-1)` |
| 3 | `[5, 3]` | `3` | **`0`** | **Return `3`** |

---

## Edge Cases & Common Pitfalls

1. **1-indexed `k`:** `k = 1` is the leftmost node (`minimum`).
2. **Thread leaks in Morris:** Returning early inside Morris breaks the tree's `right` pointers permanently for subsequent queries; either finish the loop or undo active threads along the path.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [03-kth-smallest-element-in-a-bst.cpp](03-kth-smallest-element-in-a-bst.cpp) — tests both `kthSmallestStack` and `kthSmallestMorris`, asserting thread restoration after Morris.
- **Pure Raw-Array C++ (Zero STL):** [03-kth-smallest-element-in-a-bst-array.cpp](03-kth-smallest-element-in-a-bst-array.cpp) — uses `RawTree` and a raw `int` array stack alongside Morris $O(1)$-space traversal.

---

## Time & Space Complexity

- **Time Complexity:** $O(h + k)$ for Stack Early-Stop; $O(n)$ for thread-safe Morris.
- **Space Complexity:** $O(h)$ for Stack; **$O(1)$** auxiliary space for Morris.
