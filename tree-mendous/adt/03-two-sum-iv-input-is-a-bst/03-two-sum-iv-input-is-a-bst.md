# 03. Two Sum IV - Input is a BST — Black-Box ADT (LeetCode #653)

- **Difficulty:** Easy
- **ADT Contract:** Pure Black-Box BST (`insert`, `remove`, `getMin`, `getMax`, `getSize`, `isEmpty`)
- **Reference:** [LeetCode 653 — Two Sum IV - Input is a BST](https://leetcode.com/problems/two-sum-iv-input-is-a-bst/)

---

## Problem Statement

Given a BST ADT instance storing unique keys and an integer target `k`, return `true` if there exist two distinct keys summing to `k`, while leaving all elements preserved in the tree afterward.

---

## Black-Box ADT Operations Used

| Method | Role in Solution |
| :--- | :--- |
| `getMin()` / `getMax()` | Simultaneous two-pointer squeeze from both sorted ends |
| `remove(x)` | Steps left or right pointer inward |
| `insert(x)` | Restores all popped keys cleanly after match/termination |
| `isEmpty()` / `getSize()` | Prevents reusing the same element twice |

---

## Algorithm Blueprint

1. If `tree.getSize() < 2`, return `false`.
2. Pop `lo = tree.getMin()` and `hi = tree.getMax()` into `backup`.
3. Loop while `lo < hi`:
   - Compute `sum = (long long)lo + hi`.
   - If `sum == k`, record `found = true` and break.
   - If `sum < k`: if `tree.isEmpty()`, break; else pop next `lo = tree.getMin()` into `backup`.
   - Else (`sum > k`): if `tree.isEmpty()`, break; else pop next `hi = tree.getMax()` into `backup`.
4. Re-insert every key from `backup` back into `tree` and return `found`.

---

## Complexity Under `ArrayBST` vs. `BalancedAVL`

| Backing Implementation | Per-Operation Cost | Total Time ($n$ keys) | Worst-Case Behavior |
| :--- | :---: | :---: | :--- |
| **`ArrayBST`** | Avg $O(\log n)$ / Worst $O(n)$ | Avg $O(n \log n)$ / Worst **$O(n^2)$** | Sorted chain degrades `getMax`/`remove` to $O(n)$ |
| **`BalancedAVL`** | **$O(\log n)$ worst** | **$O(n \log n)$ worst** | Balanced $O(\log n)$ height maintained on all pops & restores |

---

## Dry-Run Trace (`{2, 3, 4, 5, 6, 7}`, `k = 10`)

| Step | `lo` | `hi` | `lo + hi` vs `10` | Action |
| :---: | :---: | :---: | :---: | :--- |
| Init | `2` | `7` | `9 < 10` | Advance `lo` (`remove` + `getMin()`) |
| 2 | `3` | `7` | **`10 == 10`** | **`found = true`, restore `backup`!** |

---

## Implementation

- **Black-Box Consumer (`template <typename BST>`):** [03-two-sum-iv-input-is-a-bst.cpp](03-two-sum-iv-input-is-a-bst.cpp) — executes normal, single-node, negative-value, and 200-node sorted stress tests on both `ArrayBST` and `BalancedAVL`.
