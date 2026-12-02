# 04. Kth Smallest Element in a BST — Black-Box ADT (LeetCode #230)

- **Difficulty:** Medium
- **Status:** Solved on LeetCode (`Acetylsphae`)
- **ADT Contract:** Pure Black-Box BST (`insert`, `remove`, `getMin`, `getSize`, `isEmpty`)
- **Reference:** [LeetCode 230 — Kth Smallest Element in a BST](https://leetcode.com/problems/kth-smallest-element-in-a-bst/)

---

## Problem Statement

Given a BST ADT instance storing unique keys and an integer `k` ($1 \le k \le \text{size}$), find the **`k`th smallest** key strictly via public BST ADT operations without losing any elements from the tree.

---

## Black-Box ADT Operations Used

| Method | Role in Solution |
| :--- | :--- |
| `getMin()` | Reads the next smallest surviving key |
| `remove(x)` | Pops the current minimum for the first `k - 1` steps |
| `insert(x)` | Restores all `k` popped keys back into the BST |
| `getSize()` / `isEmpty()` | Validates $1 \le k \le \text{size}$ and tree preservation |

---

## Algorithm Blueprint

1. Validate `1 <= k && k <= tree.getSize()`.
2. Pop `k` times: `m = tree.getMin(); tree.remove(m); backup.push_back(m);`.
3. The $k$-th popped value is `ans`.
4. Re-insert every key from `backup` back into `tree` and return `ans`.

---

## Complexity Under `ArrayBST` vs. `BalancedAVL`

| Backing Implementation | Per-Operation Cost | Total Time ($k$ pops) | Worst-Case Behavior |
| :--- | :---: | :---: | :--- |
| **`ArrayBST`** | Avg $O(\log n)$ / Worst $O(n)$ | Avg $O(k \log n)$ / Worst **$O(k \cdot n)$** | Skewed chain degrades `getMin` + `remove` to $O(n)$ |
| **`BalancedAVL`** | **$O(\log n)$ worst** | **$O(k \log n)$ worst** | Guaranteed $O(\log n)$ height per pop and restore |

---

## Dry-Run Trace (`{1, 2, 3, 4, 5, 6}`, `k = 3`)

| Pop # | `m = getMin()` | `backup` | Tree Size Left |
| :---: | :---: | :--- | :---: |
| `1` | `1` | `[1]` | `5` |
| `2` | `2` | `[1, 2]` | `4` |
| **`3`** | **`3`** | `[1, 2, 3]` | `3` |
| *Restore* | Re-insert `1, 2, 3` | — | **`6` (ans = `3`)** |

---

## Implementation

- **Black-Box Consumer (`template <typename BST>`):** [04-kth-smallest-element-in-a-bst.cpp](04-kth-smallest-element-in-a-bst.cpp) — tests `k = 1`, mid, `k = n`, and sorted 200-node stress queries across `ArrayBST` and `BalancedAVL`.
