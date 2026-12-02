# 15. Path Sum III (LeetCode #437)

- **Difficulty:** Medium
- **Pattern:** Prefix Sum Backtracking DFS on Trees (Custom Hash Map) / Nested Root-Start DFS
- **Reference:** [LeetCode 437 — Path Sum III](https://leetcode.com/problems/path-sum-iii/)

---

## Problem Statement

Given the `root` of a binary tree and an integer `targetSum`, return the **number of paths** where the sum of the values along the path equals `targetSum`. The path **does not need to start or end at the root or a leaf**, but it must go **downwards** (from parent nodes to child nodes).

### Examples

```text
Example 1:
          10
         /  \
        5   -3
       / \    \
      3   2   11
     / \   \
    3  -2   1
targetSum = 8 -> Output: 3   (paths: 5->3, 5->2->1, -3->11)

Example 2:
targetSum = 0 on single node [0] -> Output: 1
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Counting **downward sub-paths** summing to `targetSum` is the tree generalization of **Subarray Sum Equals K (LC #560)**! Every downward path from ancestor `a` (exclusive) to node `u` (inclusive) has sum `prefix[u] - prefix[a] == targetSum`, so we only need to look up how many active ancestor prefixes equal `prefix[u] - targetSum`!

### 2. Brute Force Bottleneck
Starting a separate downward DFS from every node `u` takes $O(n^2)$ on skewed trees (and $O(n \log n)$ on balanced trees). Prefix sum tracking during a single preorder DFS cuts total time to **$O(n)$**!

### 3. Data Structure Design
Because STL associative containers (`unordered_map`, `map`) are banned:
- **Nested DFS ($O(n^2)$ worst):** Zero auxiliary hash structures; runs `countFrom(u, rem)` starting from every node.
- **Prefix Sum Backtracking DFS ($O(n)$ time):** Uses a compact **custom open-addressing hash table** (`PrefixHashTable`) mapping `long long prefixSum -> int frequency`:
  1. Seed `table.add(0, 1)` so paths starting directly at `root` count properly.
  2. At node `u`: `currSum += t.val[u]`; add `table.get(currSum - targetSum)` to `ans`.
  3. Increment `table.add(currSum, +1)`, recurse left and right.
  4. **Backtrack on exit:** Decrement `table.add(currSum, -1)` so sibling branches never leak unrelated prefixes!

### 4. Algorithm Blueprint
1. Check `u == -1`.
2. Update `currSum += t.val[u]` using `long long` (prevent 32-bit overflow!).
3. Add `table.get(currSum - targetSum)` to `total`.
4. `table.add(currSum, 1)`, recurse left & right, then `table.add(currSum, -1)`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Nested DFS From Every Node** | $O(n^2)$ worst / $O(n \log n)$ avg | $O(h)$ stack | Start downward search at each vertex | Zero extra structures, quadratic on skewed chains |
| **Prefix Sum DFS (Custom Hash Table)** | **$O(n)$** | $O(n)$ table + $O(h)$ stack | `currSum - targetSum` lookup + backtrack | Strict linear time with zero STL `unordered_map` |

---

## Step-by-Step Dry-Run Trace (`10 -> 5 -> 3` with `targetSum = 8`)

| Node | `currSum` | Query `currSum - 8` | Matches Found | Active Prefix Map (non-zero) |
| :---: | :---: | :---: | :---: | :--- |
| *(init)* | `0` | — | `0` | `{0: 1}` |
| `10` | `10` | `2` | `0` | `{0: 1, 10: 1}` |
| `5` | `15` | `7` | `0` | `{0: 1, 10: 1, 15: 1}` |
| `3` | `18` | **`10`** | **`+1`** (`5 -> 3`) | `{0: 1, 10: 1, 15: 1, 18: 1}` |
| *(backtrack `3`)* | — | — | — | `{0: 1, 10: 1, 15: 1}` (`18` removed) |

---

## Edge Cases & Common Pitfalls

1. **Forgetting to backtrack (`table.add(currSum, -1)`):** Left subtree prefixes would falsely match right subtree paths!
2. **32-bit integer overflow on deep paths:** With node values up to $10^9$ (`[1000000000, 1000000000, 294967296, ...]`), `currSum` exceeds `INT_MAX` $\implies$ always store running sums in `long long`.
3. **Querying BEFORE inserting `currSum`:** If `targetSum == 0`, inserting `currSum` before querying would count an invalid **empty** 0-node path!

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [15-path-sum-iii.cpp](15-path-sum-iii.cpp) — tests both `pathSumNested` and `pathSumPrefix` (using custom open-addressing `PrefixHashTable`), including `10^9` overflow paths and `targetSum = 0`.
- **Pure Raw-Array C++ (Zero STL):** [15-path-sum-iii-array.cpp](15-path-sum-iii-array.cpp) — implements both nested DFS and open-addressing prefix hash table on `RawTree` and fixed arrays (`#define HASH_CAP 2048`).

---

## Time & Space Complexity

- **Time Complexity:** **$O(n)$** for Prefix Sum DFS ($O(n^2)$ worst case for Nested DFS).
- **Space Complexity:** $O(n)$ for the custom hash table + $O(h)$ recursion stack.
