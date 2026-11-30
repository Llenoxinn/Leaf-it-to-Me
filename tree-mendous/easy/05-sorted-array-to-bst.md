# 05. Convert Sorted Array to Binary Search Tree (LeetCode #108)

- **Difficulty:** Easy
- **Pattern:** Divide & Conquer Balanced BST Construction
- **Reference:** [LeetCode 108 — Convert Sorted Array to Binary Search Tree](https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/)

---

## Problem Statement

Given an integer array `nums` sorted in **strictly ascending order**, convert it into a **height-balanced** Binary Search Tree.

### Example
```text
Input:  nums = [-10, -3, 0, 5, 9]
Output:         0
               / \
            -10   5
               \   \
               -3   9
```

---

## How to Approach This Problem

### Why Naive BST Insertion Fails Here!
Remember CMSC 123 BST worst case: inserting a sorted array left-to-right into a standard BST produces a **skewed linked list** of height $n - 1$!

### Divide & Conquer Insight
To guarantee height balance ($|h_L - h_R| \le 1$) at every node:
1. Choose the **middle element** `mid = lo + (hi - lo) / 2` as the root — this splits the remaining elements into two halves differing in size by at most 1!
2. Recursively build `root->left = build(nums, lo, mid - 1)`.
3. Recursively build `root->right = build(nums, mid + 1, hi)`.
4. Base case: `if (lo > hi) return NULL`.

---

## Dry-Run Trace (`[-10, -3, 0, 5, 9]`)

| Call `(lo, hi)` | `mid` | `nums[mid]` | Left Subcall | Right Subcall |
| :---: | :---: | :---: | :---: | :---: |
| `(0, 4)` | `2` | `0` | `(0, 1)` | `(3, 4)` |
| `(0, 1)` | `0` | `-10` | `(0, -1)` -> `NULL` | `(1, 1)` -> `-3` |
| `(3, 4)` | `3` | `5` | `(3, 2)` -> `NULL` | `(4, 4)` -> `9` |

---

## Complexity
- **Time:** $O(n)$ — creates each of the $n$ nodes once.
- **Space:** $O(\log n)$ recursion stack (tree is guaranteed height-balanced!).

---

## Implementation
- **C++ Solution:** [05-sorted-array-to-bst.cpp](05-sorted-array-to-bst.cpp)
