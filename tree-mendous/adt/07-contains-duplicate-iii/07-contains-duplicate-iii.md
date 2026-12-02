# 07. Contains Duplicate III — Black-Box ADT (LeetCode #220)

- **Difficulty:** Hard
- **ADT Contract:** Pure Black-Box BST (`insert`, `remove`, `getCeil`, `getSize`)
- **Reference:** [LeetCode 220 — Contains Duplicate III](https://leetcode.com/problems/contains-duplicate-iii/)

---

## Problem Statement

Given an integer array `nums` and two integers `indexDiff` and `valueDiff`, return `true` if there exists a pair of indices `(i, j)` such that:
- `i != j`,
- `abs(i - j) <= indexDiff`, and
- `abs(nums[i] - nums[j]) <= valueDiff`.

---

## Black-Box ADT Operations Used

| Method | Role in Solution |
| :--- | :--- |
| `getCeil(lo, out)` | Finds the smallest window element `>= nums[i] - valueDiff` in $O(h)$ |
| `insert(x)` | Adds `nums[i]` into the sliding window BST |
| `remove(x)` | Evicts expired element `nums[i - indexDiff]` outside the window |
| `getSize()` | Tracks active window cardinality ($\le \text{indexDiff}$) |

---

## Algorithm Blueprint

1. If `indexDiff <= 0 || valueDiff < 0`, return `false`.
2. Maintain a sliding-window `BST window` containing up to `indexDiff` recent values.
3. For each index `i = 0 .. n - 1`:
   - Compute `long long lo = (long long)nums[i] - valueDiff;` and `long long hi = (long long)nums[i] + valueDiff;`.
   - Clamp `queryLo = (lo < INT_MIN) ? INT_MIN : (lo > INT_MAX ? INT_MAX : (int)lo)`.
   - Only if `lo <= INT_MAX`, query `window.getCeil(queryLo, cand)`: if found and `(long long)cand <= hi`, **return `true`**!
   - Insert `nums[i]` into `window`. *(Note: since duplicate values within the window always match `cand == nums[i]` with difference `0 <= valueDiff`, `window` never holds duplicate keys before returning!)*
   - If `i >= indexDiff`, call `window.remove(nums[i - indexDiff])`.
4. Return `false`.

---

## Complexity Under `ArrayBST` vs. `BalancedAVL`

| Backing Implementation | Per-Element Window Op | Total Time ($n$ items, window $k$) | Sorted Input Risk |
| :--- | :---: | :---: | :--- |
| **`ArrayBST`** | Avg $O(\log k)$ / Worst $O(k)$ | Avg $O(n \log k)$ / Worst **$O(n \cdot k)$** | Increasing sequence builds skewed sliding tree |
| **`BalancedAVL`** | **$O(\log k)$ worst** | **$O(n \log k)$ worst** | Rotations guarantee $O(n \log k)$ even on sorted streams |

---

## Dry-Run Trace (`nums = [1, 5, 9, 1, 5, 9]`, `indexDiff = 2, valueDiff = 3`)

| `i` | `nums[i]` | Range `[lo, hi]` | `window.getCeil(lo)` | Match? | Window After Evict |
| :---: | :---: | :---: | :---: | :---: | :--- |
| `0` | `1` | `[-2, 4]` | none | No | `{1}` |
| `1` | `5` | `[2, 8]` | none (`1 < 2`) | No | `{1, 5}` |
| `2` | `9` | `[6, 12]` | none | No | `{5, 9}` (evict `1`) |
| `3` | `1` | `[-2, 4]` | none (`5 > 4`) | No | `{1, 9}` (evict `5`) |
| `4` | `5` | `[2, 8]` | none (`9 > 8`) | No | `{1, 5}` (evict `9`) |
| `5` | `9` | `[6, 12]` | none | **No (`false`)** | — |

---

## Edge Cases & Common Pitfalls

1. **Signed integer overflow (`INT_MIN - valueDiff` / `INT_MAX + valueDiff`):** Always compute `lo` and `hi` in `long long`, and guard `lo <= INT_MAX` before casting to `int` for `getCeil`.
2. **`indexDiff == 0`:** Cannot satisfy `i != j`, so return `false` immediately.

---

## Implementation

- **Black-Box Consumer (`template <typename BST>`):** [07-contains-duplicate-iii.cpp](07-contains-duplicate-iii.cpp) — tests positive/negative cases, `INT_MIN`/`INT_MAX` overflow boundaries, and sorted adversarial streams on `ArrayBST` and `BalancedAVL`.
