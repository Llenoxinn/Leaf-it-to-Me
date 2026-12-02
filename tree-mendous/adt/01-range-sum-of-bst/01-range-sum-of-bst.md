# 01. Range Sum of BST — Black-Box ADT (LeetCode #938)

- **Difficulty:** Easy
- **ADT Contract:** Pure Black-Box BST (`insert`, `remove`, `getMin`, `getSize`, `isEmpty`)
- **Reference:** [LeetCode 938 — Range Sum of BST](https://leetcode.com/problems/range-sum-of-bst/)

---

## Problem Statement

Given a BST ADT instance storing unique keys and an inclusive integer interval `[low, high]`, compute the sum of all keys inside `[low, high]` **without modifying the final contents of the tree** and **without accessing any internal node pointers or indices**.

---

## Black-Box ADT Operations Used

| Method | Role in Solution |
| :--- | :--- |
| `getMin()` | Extracts keys in strictly ascending order |
| `remove(x)` | Pops the current minimum key so the next smallest becomes `getMin()` |
| `insert(x)` | Restores all popped keys after the query finishes |
| `isEmpty()` / `getSize()` | Controls the drain-and-restore loop and verifies preservation |

---

## Algorithm Blueprint

1. Drain the BST in sorted ascending order by repeatedly reading `m = tree.getMin()` and calling `tree.remove(m)`.
2. Push each `m` into a temporary `backup` list so no key is lost.
3. Whenever `low <= m && m <= high`, add `m` to `total`.
4. Re-insert every key from `backup` back into `tree` so the tree remains intact after returning.

*(Note: Because black-box `BST` only exposes ordered-set operations rather than internal child branches, draining takes $n$ `getMin` + `remove` calls.)*

---

## Complexity Under `ArrayBST` vs. `BalancedAVL`

| Backing Implementation | Per-Operation Cost | Total Time ($n$ keys) | Worst-Case on Sorted Input |
| :--- | :---: | :---: | :---: |
| **`ArrayBST`** *(Unbalanced Iterative)* | Avg $O(\log n)$ / Worst $O(n)$ | Avg $O(n \log n)$ / Worst **$O(n^2)$** | Degenerates into height $n - 1$ chain! |
| **`BalancedAVL`** *(Self-Balancing)* | **$O(\log n)$ worst** | **$O(n \log n)$ worst** | Rotations keep height $O(\log n)$ even on sorted backup! |

---

## Dry-Run Trace (`tree = {3, 5, 7, 10, 15, 18}`, `low = 7, high = 15`)

| Popped `m = getMin()` | In `[7, 15]`? | `total` | `backup` |
| :---: | :---: | :---: | :--- |
| `3`, `5` | No | `0` | `[3, 5]` |
| `7`, `10`, `15` | Yes | `32` | `[3, 5, 7, 10, 15]` |
| `18` | No | `32` | `[3, 5, 7, 10, 15, 18]` |
| *Restore* | — | **`32`** | Re-insert `[3..18]` (`size == 6`) |

---

## Implementation

- **Black-Box Consumer (`template <typename BST>`):** [01-range-sum-of-bst.cpp](01-range-sum-of-bst.cpp) — compiles against [../tree_adt.hpp](../tree_adt.hpp) and executes all assertions plus a 200-element sorted adversarial stress test on both `ArrayBST` and `BalancedAVL`.
