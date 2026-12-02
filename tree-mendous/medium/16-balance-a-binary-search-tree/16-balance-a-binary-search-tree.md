# 16. Balance a Binary Search Tree (LeetCode #1382)

- **Difficulty:** Medium
- **Pattern:** Inorder Extract + Midpoint Rebuild ($O(n)$ Space) / Day-Stout-Warren (DSW) $O(1)$-Space Vine Compression
- **Reference:** [LeetCode 1382 — Balance a Binary Search Tree](https://leetcode.com/problems/balance-a-binary-search-tree/)

---

## Problem Statement

Given the `root` of a Binary Search Tree (BST), return a **balanced** Binary Search Tree with the exact same node values (where the depth of two subtrees of every node never differs by more than `1`).

### Examples

```text
Input:  1                       Output:      2
         \                                  / \
          2                                1   3
           \                                    \
            3                                    4
             \
              4
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Rebalancing an arbitrary skewed BST into height $O(\log n)$ can be done cleanly in two ways:
1. Extract the sorted inorder node sequence and rebuild via midpoint divide & conquer (LC #108).
2. Use the **Day-Stout-Warren (DSW) Algorithm** to rotate the tree in-place into a right-skewed vine (backbone) and then compress it via $O(n)$ left rotations using **$O(1)$ extra space**!

### 2. Brute Force Bottleneck
Re-inserting every key into an AVL tree allocates fresh structures or runs $O(n \log n)$ rotations. Both midpoint rebuild and DSW run in linear **$O(n)$ time**!

### 3. Data Structure Design
Inside `TreeArena`:
- **Approach 1 (Inorder Extract + Midpoint Rebuild):** Collects existing node indices inorder into `nodes[]` (reusing nodes in-place without allocating new ones!), then sets `left`/`right` via `mid = lo + (hi - lo) / 2`.
- **Approach 2 (DSW Vine-Compression, $O(1)$ Extra Space):**
  - `makeVine`: repeatedly right-rotates any node that has `left[curr] != -1` until the tree becomes a right-only sorted vine of length $n$.
  - `compressSpine`: left-rotates every alternate pair along the right spine `n - m` times (where $m = 2^{\lfloor \log_2(n + 1) \rfloor} - 1$), then repeatedly halves $m \gets \lfloor m / 2 \rfloor$ and compresses `m` times!

### 4. Algorithm Blueprint (DSW)
1. If `root == -1`, return `-1`.
2. Right-rotate all left branches into a sorted right-spine (`head = makeVine(t, root, n)`).
3. Find largest $m = 2^k - 1 \le n$.
4. Perform `n - m` left-rotations along the spine (`compressSpine(t, head, n - m)`).
5. While `m > 1`: `m /= 2`, `head = compressSpine(t, head, m)`.
6. Return `head`.

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Time | Space (Aux) | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Inorder Extract + Midpoint Rebuild** | $O(n)$ | $O(n)$ node list | Reuse node indices sorted inorder + midpoint split | Very simple & balanced; uses $O(n)$ temporary index vector |
| **Day-Stout-Warren (DSW) Algorithm** | **$O(n)$** | **$O(1)$** | Right-rotate to vine, then compress with left rotations | True $O(n)$ time and **$O(1)$** auxiliary space in place! |

---

## Step-by-Step Dry-Run Trace (`1 -> 2 -> 3 -> 4`, $n = 4$ via DSW)

| Stage | Count $m$ / Rotations | Resulting Tree |
| :--- | :---: | :--- |
| `makeVine` | $n = 4$ | `1 -> 2 -> 3 -> 4` (already a vine) |
| Initial excess | $m = 2^2 - 1 = 3$, rotate $4 - 3 = 1$ time | `2(1, 3 -> 4)` |
| `m = 3 / 2 = 1` | rotate `1` time at root `2` | **`3(2(1), 4)`** (height balanced!) |

---

## Edge Cases & Common Pitfalls

1. **Off-by-one in $m = 2^{\lfloor \log_2(n + 1) \rfloor} - 1$:** When $n = 3$ or $n = 7$ (already $2^k - 1$), $m$ must equal $n$ (`while (pow2 <= n + 1) pow2 *= 2; m = (pow2 / 2) - 1;`), NOT $n - 1$ or smaller!
2. **Updating child pointers during midpoint rebuild:** Remember to reset leaf children to `-1` (which happens naturally when `lo > hi` returns `-1`).
3. **Empty / single-node tree:** Both return cleanly with height `<= 1`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [16-balance-a-binary-search-tree.cpp](16-balance-a-binary-search-tree.cpp) — tests both `balanceBSTRebuild` and `balanceBSTDSW`, verifying AVL balance invariant and identical sorted inorder output.
- **Pure Raw-Array C++ (Zero STL):** [16-balance-a-binary-search-tree-array.cpp](16-balance-a-binary-search-tree-array.cpp) — runs both solutions on `RawTree`.

---

## Time & Space Complexity

- **Time Complexity:** **$O(n)$** for both Rebuild and DSW (every node rotated at most a constant number of times across vine creation and compression!).
- **Space Complexity:** $O(n)$ for Inorder Rebuild; **$O(1)$** auxiliary space for DSW.
