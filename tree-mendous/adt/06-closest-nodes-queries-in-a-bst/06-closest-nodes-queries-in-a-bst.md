# 06. Closest Nodes Queries in a BST — Black-Box ADT (LeetCode #2476)

- **Difficulty:** Medium
- **ADT Contract:** Pure Black-Box BST (`insert`, `getFloor`, `getCeil`)
- **Reference:** [LeetCode 2476 — Closest Nodes Queries in a Binary Search Tree](https://leetcode.com/problems/closest-nodes-queries-in-a-binary-search-tree/)

---

## Problem Statement

Given a BST ADT instance and an integer array `queries`, for each `queries[i]` find `[mini, maxi]` where:
- `mini` is the **largest value in the BST $\le$ `queries[i]`** (`-1` if none exists),
- `maxi` is the **smallest value in the BST $\ge$ `queries[i]`** (`-1` if none exists).

---

## Black-Box ADT Operations Used

| Method | Role in Solution |
| :--- | :--- |
| `insert(x)` | Populates the BST ADT instance |
| `getFloor(q, out)` | Directly answers `mini` in $O(h)$ without modifying the tree |
| `getCeil(q, out)` | Directly answers `maxi` in $O(h)$ without modifying the tree |

---

## Algorithm Blueprint

1. For every `q` in `queries`:
   - `int floorVal = -1; if (!tree.getFloor(q, floorVal)) floorVal = -1;`
   - `int ceilVal = -1; if (!tree.getCeil(q, ceilVal)) ceilVal = -1;`
   - Append `{floorVal, ceilVal}` to `ans`.
2. Notice: **Why LeetCode #2476 TLEs on unbalanced BSTs!** Sorted or skewed BST inputs give height $h = n - 1$, turning $m$ `getFloor`/`getCeil` calls into $O(m \cdot n)$ under `ArrayBST` vs. **$O(m \log n)$** worst-case under `BalancedAVL`!

---

## Complexity Under `ArrayBST` vs. `BalancedAVL`

| Backing Implementation | Single `getFloor`/`getCeil` | $m$ Queries ($n$ keys) | Skewed Tree Risk |
| :--- | :---: | :---: | :--- |
| **`ArrayBST`** *(Unbalanced)* | Avg $O(\log n)$ / Worst $O(n)$ | Avg $O(m \log n)$ / Worst **$O(m \cdot n)$** | Skewed tree triggers quadratic query TLE! |
| **`BalancedAVL`** *(Self-Balancing)* | **$O(\log n)$ worst** | **$O(m \log n)$ worst** | Guaranteed logarithmic height on every input |

---

## Dry-Run Trace (`tree = {1, 2, 4, 6, 9, 13, 14, 15}`, `queries = [2, 5, 16]`)

| Query `q` | `getFloor(q)` | `getCeil(q)` | Result `[mini, maxi]` |
| :---: | :---: | :---: | :---: |
| `2` | `2` (exact hit) | `2` (exact hit) | `[2, 2]` |
| `5` | `4` | `6` | `[4, 6]` |
| `16` | `15` | `false` $\to$ `-1` | `[15, -1]` |

---

## Implementation

- **Black-Box Consumer (`template <typename BST>`):** [06-closest-nodes-queries-in-a-bst.cpp](06-closest-nodes-queries-in-a-bst.cpp) — verifies exact matches, between-key gaps, out-of-range queries, and 300-node sorted adversarial queries on both `ArrayBST` and `BalancedAVL`.
