# 02. Validate Binary Search Tree (LeetCode #98)

- **Difficulty:** Medium
- **Pattern:** Top-Down `(lo, hi)` Range Propagation (vs. Inorder Monotonicity)
- **Reference:** [LeetCode 98 — Validate Binary Search Tree](https://leetcode.com/problems/validate-binary-search-tree/)

---

## Problem Statement

Given the `root` of a binary tree, determine if it is a **valid Binary Search Tree**:
- The entire left subtree of every node contains only keys **strictly less** than the node's key.
- The entire right subtree of every node contains only keys **strictly greater** than the node's key.

### Classic Trap Example
```text
        5
       / \
      1   6
         / \
        4   7
Output: false!  (4 < 6 looks locally valid, but 4 < 5 violates root 5's right-subtree bound!)
```

---

## How to Approach This Problem

### Why Local Child Checks Fail
Checking only `left->val < root->val && root->val < right->val` misses node `4` in the example above! Every ancestor places a **global range bound** `(lo, hi)` on all descendants:
- When moving **left** from `node`, tighten the upper bound: `(lo, node->val)`.
- When moving **right** from `node`, tighten the lower bound: `(node->val, hi)`.
- Use `long long` bounds (`LLONG_MIN`, `LLONG_MAX`) so `INT_MIN` and `INT_MAX` keys don't overflow or fail boundary checks!

---

## Dry-Run Trace (Trap Tree `5(1, 6(4, 7))`)

| Node | Allowed Range `(lo, hi)` | Valid? | Next Bounds |
| :---: | :---: | :---: | :--- |
| `5` | `(-inf, +inf)` | Yes | Left `(-inf, 5)`, Right `(5, +inf)` |
| `1` | `(-inf, 5)` | Yes | — |
| `6` | `(5, +inf)` | Yes | Left `(5, 6)`, Right `(6, +inf)` |
| `4` | `(5, 6)` | **NO! (`4 <= 5`)** | Return **`false`** immediately! |

---

## Complexity
- **Time:** $O(n)$ — visits each node at most once.
- **Space:** $O(h)$ recursion stack.

---

## Implementation
- **C++ Solution:** [02-validate-binary-search-tree.cpp](02-validate-binary-search-tree.cpp)
