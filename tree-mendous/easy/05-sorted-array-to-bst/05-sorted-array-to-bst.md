# 05. Convert Sorted Array to Binary Search Tree (LeetCode #108)

- **Difficulty:** Easy
- **Pattern:** Divide & Conquer Balanced BST Construction
- **Reference:** [LeetCode 108 — Convert Sorted Array to Binary Search Tree](https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/)

---

## Problem Statement

Given an integer array `nums` sorted in **strictly ascending order**, convert it into a **height-balanced** Binary Search Tree.

### Examples

```text
Example 1:
Input:  nums = [-10, -3, 0, 5, 9]
Output:         0
               / \
            -10   5
               \   \
               -3   9

Example 2:
Input:  nums = [1, 3]
Output:    3       (or  1  )
          /              \
         1                3
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Building a **height-balanced** BST from a sorted array requires splitting elements evenly around the root at every subtree $\rightarrow$ **Midpoint Divide & Conquer**.

### 2. Brute Force Bottleneck
Inserting a sorted array sequentially into a plain unbalanced BST creates a right-skewed chain of height $n - 1$ taking $O(n^2)$ total insertion time (unless using an AVL/balanced tree with rotations). Direct midpoint selection avoids rotations entirely and builds an already balanced tree in $O(n)$.

### 3. Data Structure Design
Both builders populate a `TreeArena`:
- **Recursive Divide & Conquer:** Splits range `[lo, hi]` at `mid = lo + (hi - lo) / 2`.
- **Iterative Range-Stack Builder:** Explicitly pushes `Frame { parentIdx, isLeft, lo, hi }` onto an explicit stack to build the exact same tree without recursion.

### 4. Algorithm Blueprint
1. Base case: if `lo > hi`, return `-1`.
2. Compute `mid = lo + (hi - lo) / 2` and allocate node `u = t.newNode(nums[mid])`.
3. `t.left[u] = buildRec(t, nums, lo, mid - 1)`.
4. `t.right[u] = buildRec(t, nums, mid + 1, hi)`.
5. Return `u`.

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive Midpoint Divide & Conquer** | $O(n)$ | $O(\log n)$ call stack | Pick `mid`, recurse `[lo, mid-1]` and `[mid+1, hi]` | Cleanest and balanced stack depth $O(\log n)$ |
| **Iterative Explicit Range Stack** | $O(n)$ | $O(\log n)$ explicit stack | Push `(parent, side, lo, hi)` frames onto stack | Zero recursion overhead; explicit frame control |

---

## Step-by-Step Dry-Run Trace (`[-10, -3, 0, 5, 9]`)

| Range `(lo, hi)` | `mid` | `nums[mid]` | Left Subrange | Right Subrange |
| :---: | :---: | :---: | :---: | :---: |
| `(0, 4)` | `2` | `0` | `(0, 1)` | `(3, 4)` |
| `(0, 1)` | `0` | `-10` | `(0, -1)` -> `-1` | `(1, 1)` -> `-3` |
| `(3, 4)` | `3` | `5` | `(3, 2)` -> `-1` | `(4, 4)` -> `9` |

---

## Edge Cases & Common Pitfalls

1. **Naive sequential BST insert:** Produces a degenerate $O(n)$-height linked list instead of $O(\log n)$-height balanced BST.
2. **Overflow in `(lo + hi) / 2`:** Always use `lo + (hi - lo) / 2`.
3. **Empty input:** Returns `-1` cleanly.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [05-sorted-array-to-bst.cpp](05-sorted-array-to-bst.cpp) — verifies both `sortedArrayToBSTRecursive` and `sortedArrayToBSTIterative` produce valid AVL-balanced BSTs matching the original sorted array inorder.
- **Pure Raw-Array C++ (Zero STL):** [05-sorted-array-to-bst-array.cpp](05-sorted-array-to-bst-array.cpp) — uses `RawTree` and a raw `Frame` array stack with `#define MAX_NODES 1024`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — each array element becomes a node in $O(1)$.
- **Space Complexity:** $O(\log n)$ auxiliary stack (plus $O(n)$ for the output tree nodes).
