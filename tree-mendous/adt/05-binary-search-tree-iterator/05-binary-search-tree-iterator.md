# 05. Binary Search Tree Iterator — Black-Box ADT (LeetCode #173)

- **Difficulty:** Medium
- **ADT Contract:** Pure Black-Box BST (`insert`, `remove`, `getMin`, `isEmpty`, `getSize`)
- **Reference:** [LeetCode 173 — Binary Search Tree Iterator](https://leetcode.com/problems/binary-search-tree-iterator/)

---

## Problem Statement

Implement a black-box `BlackBoxBSTIterator<BST>` exposing `hasNext()` and `next()` over the ascending order of a BST ADT instance without touching any internal node pointers, indices, or spine structures.

---

## Black-Box ADT Operations Used

| Method | Role in Solution |
| :--- | :--- |
| `insert(x)` | Populates iterator's internal BST and restores source BST after cloning |
| `getMin()` | Reads the smallest remaining value in $O(h)$ |
| `remove(x)` | Consumes the yielded minimum to advance iterator state |
| `isEmpty()` / `getSize()` | Powers `hasNext()` in $O(1)$ |

---

## Algorithm Blueprint

1. Construct `BlackBoxBSTIterator(BST &src)`: drain `src` non-destructively using `getMin()`/`remove()`, insert every element into both internal `BST working` and `backup`, then restore `src` from `backup` so `src` remains completely unchanged.
2. `hasNext()` returns `!working.isEmpty()`.
3. `next()` asserts `hasNext()`, reads `m = working.getMin()`, calls `working.remove(m)`, and returns `m`.

---

## Complexity Under `ArrayBST` vs. `BalancedAVL`

| Backing Implementation | `hasNext()` | `next()` Cost | Full Iteration ($n$ calls) |
| :--- | :---: | :---: | :---: |
| **`ArrayBST`** | $O(1)$ | Avg $O(\log n)$ / Worst $O(n)$ | Avg $O(n \log n)$ / Worst **$O(n^2)$** |
| **`BalancedAVL`** | $O(1)$ | **$O(\log n)$ worst** | **$O(n \log n)$ worst** |

---

## Dry-Run Trace (`{7, 3, 15, 9, 20}`)

| Call | Returned | Remaining `working.getSize()` |
| :--- | :---: | :---: |
| `next()` | `3` | `4` |
| `next()` | `7` | `3` |
| `next()` | `9` | `2` |
| `next()` | `15` | `1` |
| `next()` | `20` | `0` (`hasNext() == false`) |

---

## Implementation

- **Black-Box Consumer (`template <typename BST>`):** [05-binary-search-tree-iterator.cpp](05-binary-search-tree-iterator.cpp) — tests `BlackBoxBSTIterator<ArrayBST>` and `BlackBoxBSTIterator<BalancedAVL>` including preservation of source tree and 200-node sorted stress iteration.
