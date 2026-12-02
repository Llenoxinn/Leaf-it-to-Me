# 08. Data Stream as Disjoint Intervals — Black-Box ADT (LeetCode #352)

- **Difficulty:** Hard
- **ADT Contract:** Pure Black-Box BST (`insert`, `remove`, `getMin`, `isEmpty`, `getSize`)
- **Reference:** [LeetCode 352 — Data Stream as Disjoint Intervals](https://leetcode.com/problems/data-stream-as-disjoint-intervals/)

---

## Problem Statement

Given a data stream input of non-negative integers $a_1, a_2, \dots, a_n$, implement `SummaryRanges` supporting:
- `addNum(value)`: adds integer `value` to the stream.
- `getIntervals()`: returns a summary of the integers seen so far as a sorted list of disjoint closed intervals `[start_i, end_i]`.

---

## Black-Box ADT Operations Used

| Method | Role in Solution |
| :--- | :--- |
| `insert(x)` | Deduplicates & stores incoming stream numbers, and restores drained values |
| `getMin()` | Extracts numbers in strictly ascending order during interval sweep |
| `remove(x)` | Pops the current minimum while building merged ranges |
| `isEmpty()` / `getSize()` | Controls interval sweep and verifies full non-destructive preservation |

---

## Algorithm Blueprint

1. **`addNum(value)`:** Simply calls `nums.insert(value)` (automatic deduplication in BST!).
2. **`getIntervals()`:**
   - If `nums.isEmpty()`, return `{}`.
   - Drain all keys via `x = nums.getMin(); nums.remove(x); backup.push_back(x);`:
     - If first interval or `x > curEnd + 1`, emit completed `[curStart, curEnd]` and start `[x, x]`.
     - Else extend `curEnd = x`.
   - Restore all drained elements from `backup` back into `nums`.
   - Return merged `intervals`.

---

## Complexity Under `ArrayBST` vs. `BalancedAVL`

| Backing Implementation | `addNum` Cost | `getIntervals` Cost | Skewed Stream Risk |
| :--- | :---: | :---: | :--- |
| **`ArrayBST`** | Avg $O(\log n)$ / Worst $O(n)$ | Avg $O(n \log n)$ / Worst **$O(n^2)$** | Sequential stream (`1, 2, 3, ...`) builds skewed chain |
| **`BalancedAVL`** | **$O(\log n)$ worst** | **$O(n \log n)$ worst** | Self-balancing handles sequential streams smoothly |

---

## Dry-Run Trace (`addNum: 1, 3, 7, 2, 6`)

| Stream Added | Sorted Keys in BST | Merged Disjoint Intervals |
| :--- | :--- | :--- |
| `1, 3, 7` | `[1, 3, 7]` | `[[1, 1], [3, 3], [7, 7]]` |
| `2` | `[1, 2, 3, 7]` | **`[[1, 3], [7, 7]]`** (`1,2,3` merged!) |
| `6` | `[1, 2, 3, 6, 7]` | **`[[1, 3], [6, 7]]`** |

---

## Implementation

- **Black-Box Consumer (`template <typename BST>`):** [08-data-stream-as-disjoint-intervals.cpp](08-data-stream-as-disjoint-intervals.cpp) — tests duplicate adds, bridge merges (`2` merging `[1,1]` and `[3,3]`), and a 200-element even/odd bridge stress test on both `ArrayBST` and `BalancedAVL`.
