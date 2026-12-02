# 08. Number of Ways to Reorder Array to Get Same BST (LeetCode #1569)

- **Difficulty:** Hard
- **Pattern:** BST Subtree Interleaving Combinatorics (`Pascal's Triangle` + Postorder `subtreeSize`)
- **Reference:** [LeetCode 1569 — Number of Ways to Reorder Array to Get Same BST](https://leetcode.com/problems/number-of-ways-to-reorder-array-to-get-same-bst/)

---

## Problem Statement

Given an array `nums` representing a permutation of integers from `1` to `n`, we insert `nums` sequentially into an initially empty Binary Search Tree (BST). Return the number of **different** permutations of `nums` that yield the **exact same BST structure**, modulo $10^9 + 7$. *(Exclude the original permutation itself!)*

### Examples

```text
Example 1:
Input:  nums = [2, 1, 3]
Output: 1   ([2, 3, 1] builds the exact same BST 2(1, 3))

Example 2:
Input:  nums = [3, 4, 5, 1, 2]
Output: 5   (C(2+2, 2) - 1 = 6 - 1 = 5 valid interleavings of [1,2] and [4,5])

Example 3:
Input:  nums = [1, 2, 3]
Output: 0
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Notice that `nums[0]` **must** stay first as the BST root! Once `nums[0]` is placed:
- Every element `< nums[0]` belongs to the **left** subtree; every element `> nums[0]` belongs to the **right** subtree.
- Elements in the left subtree and elements in the right subtree **never interfere with each other** — their relative internal order only affects their own subtrees, while **their slots among the remaining `szL + szR` positions** can be interleaved in any of $\binom{sz_L + sz_R}{sz_L}$ ways!

### 2. Brute Force Bottleneck
Generating all $n!$ permutations and inserting each into a BST explodes exponentially. Decomposing recursively by BST structure computes the exact count in $O(n^2)$!

### 3. Data Structure Design
- **Pascal's Triangle (`C[i][j] % MOD`):** Precomputes $\binom{a+b}{a} \pmod{10^9 + 7}$ without modular division!
- **Approach 1 (Sub-Array Partitioning DFS):** Splits `nums` into `left` and `right` sub-vectors recursively (`O(n^2)` time & vector allocations).
- **Approach 2 (Actual BST Build + Bottom-Up Postorder Combinatorics):** Inserts `nums` into `TreeArena` once ($O(n \cdot h)$), then computes `{sz, ways}` bottom-up in **$O(n)$** without creating temporary arrays!

### 4. Algorithm Blueprint
1. Precompute Pascal's triangle `C` up to size `n`.
2. For each BST subtree root `u` with left child `L` and right child `R`:
   - `sz[u] = 1 + sz[L] + sz[R]`.
   - `ways[u] = C[sz[L] + sz[R]][sz[L]] * ways[L] % MOD * ways[R] % MOD`.
3. Subtract 1 for the original array: `(ways[root] - 1 + MOD) % MOD`.

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Sub-Array Partitioning + Pascal** | $O(n^2)$ | $O(n^2)$ Pascal + sub-vectors | Partition `nums` into `< root` and `> root` at every call | Simple recursive expression; allocates many sub-vectors |
| **BST Build + Postorder Subtree DP** | $O(n^2)$ build/Pascal ($O(n)$ DP) | $O(n^2)$ Pascal (or $O(n)$ w/ inv) | Build BST once in `TreeArena`, count bottom-up | Zero sub-array copies during recursion; directly mirrors BST topology |

---

## Step-by-Step Dry-Run Trace (`nums = [3, 4, 5, 1, 2]`)

| Subtree Root | Left Subtree `L` | Right Subtree `R` | `C[szL + szR][szL]` | `ways(L)`, `ways(R)` | Subtree `ways` |
| :---: | :---: | :---: | :---: | :---: | :---: |
| `1` | `[]` (`sz=0`) | `[2]` (`sz=1`) | `C[1][0] = 1` | `1`, `1` | `1` |
| `4` | `[]` (`sz=0`) | `[5]` (`sz=1`) | `C[1][0] = 1` | `1`, `1` | `1` |
| `3` | `[1, 2]` (`sz=2`) | `[4, 5]` (`sz=2`) | **`C[4][2] = 6`** | `1`, `1` | `6 * 1 * 1 = 6` |
| *Final* | — | — | Subtract 1 | — | **`6 - 1 = 5`** |

---

## Edge Cases & Common Pitfalls

1. **Forgetting `- 1` at the end:** The problem counts **other** permutations that yield the same BST, so subtract 1 (`(ways - 1 + MOD) % MOD` to avoid `-1` if `ways == 0` under mod).
2. **Modular overflow in `C * waysL * waysR`:** Always cast intermediates to `long long` and reduce `% MOD` after **each** multiplication!

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [08-number-of-ways-to-reorder-array-to-get-same-bst.cpp](08-number-of-ways-to-reorder-array-to-get-same-bst.cpp) — tests both `numOfWaysPartition` and `numOfWaysTreeDP`.
- **Pure Raw-Array C++ (Zero STL):** [08-number-of-ways-to-reorder-array-to-get-same-bst-array.cpp](08-number-of-ways-to-reorder-array-to-get-same-bst-array.cpp) — runs both solutions on `RawTree` and a fixed Pascal table (`#define MAX_N 64`).

---

## Time & Space Complexity

- **Time Complexity:** $O(n^2)$ for Pascal precomputation and BST construction on skewed inputs.
- **Space Complexity:** $O(n^2)$ for Pascal table (plus $O(n)$ tree nodes).
