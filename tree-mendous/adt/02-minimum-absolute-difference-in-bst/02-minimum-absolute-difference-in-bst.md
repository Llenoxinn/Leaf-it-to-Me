# 02. Minimum Absolute Difference in BST — Black-Box ADT (LeetCode #530)

- **Difficulty:** Easy
- **ADT Contract:** Pure Black-Box BST (`insert`, `remove`, `getMin`, `getSize`, `isEmpty`)
- **Reference:** [LeetCode 530 — Minimum Absolute Difference in BST](https://leetcode.com/problems/minimum-absolute-difference-in-bst/)

---

## Problem Statement

Given a BST ADT instance with at least two distinct keys, find the **minimum absolute difference** between any two keys using only black-box BST operations, preserving all original elements afterward.

---

## Black-Box ADT Operations Used

| Method | Role in Solution |
| :--- | :--- |
| `getMin()` / `remove(x)` | Streams all keys in sorted order |
| `insert(x)` | Restores all drained keys cleanly |
| `isEmpty()` / `getSize()` | Guards loop termination and preservation assertion |

---

## Algorithm Blueprint

1. Repeatedly extract `curr = tree.getMin()` and `tree.remove(curr)`, pushing `curr` into `backup`.
2. Track `hasPrev` and `prev`: update `best = min(best, curr - prev)` on every pop after the first.
3. Re-insert every element in `backup` back into `tree` and return `best`.

---

## Complexity Under `ArrayBST` vs. `BalancedAVL`

| Backing Implementation | Per-Operation Cost | Total Time ($n$ keys) | Worst-Case Behavior |
| :--- | :---: | :---: | :--- |
| **`ArrayBST`** | Avg $O(\log n)$ / Worst $O(n)$ | Avg $O(n \log n)$ / Worst **$O(n^2)$** | Sorted restore creates a skewed chain! |
| **`BalancedAVL`** | **$O(\log n)$ worst** | **$O(n \log n)$ worst** | Rebalancing prevents skew on both drain and sorted restore |

---

## Dry-Run Trace (`{236, 104, 701, 227, 911}`)

| Popped `curr` | `prev` | `curr - prev` | `best` |
| :---: | :---: | :---: | :---: |
| `104` | — | — | `INT_MAX` |
| `227` | `104` | `123` | `123` |
| `236` | `227` | **`9`** | **`9`** |
| `701` | `236` | `465` | `9` |
| `911` | `701` | `210` | **`9`** |

---

## Implementation

- **Black-Box Consumer (`template <typename BST>`):** [02-minimum-absolute-difference-in-bst.cpp](02-minimum-absolute-difference-in-bst.cpp) — verified identically against `ArrayBST` and `BalancedAVL`.
