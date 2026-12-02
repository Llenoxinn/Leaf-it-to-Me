# 14. Two Sum IV - Input is a BST (LeetCode #653)

- **Difficulty:** Easy
- **Pattern:** Dual Stack BST Iterators ($O(h)$ Space Two-Pointers) / Inorder Array Two-Pointers
- **Reference:** [LeetCode 653 — Two Sum IV - Input is a BST](https://leetcode.com/problems/two-sum-iv-input-is-a-bst/)

---

## Problem Statement

Given the `root` of a Binary Search Tree and an integer `k`, return `true` if there exist **two distinct elements** in the BST such that their sum is equal to `k`, and `false` otherwise.

### Examples

```text
        5
       / \
      3   6
     / \   \
    2   4   7

Example 1: k = 9  -> true   (2 + 7 = 9 or 3 + 6 = 9)
Example 2: k = 28 -> false
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Solving **Two Sum** inside a **BST** avoids `unordered_set` completely by turning BST inorder traversal into **Two Pointers on a sorted sequence**: either flatten into an array and walk `l < r`, or lazily step **two stack-based BST iterators** (one ascending `next()`, one descending `prev()`) in **$O(h)$ space**!

### 2. Brute Force Bottleneck
Testing every node `u` with `search(root, k - val[u])` takes $O(n \cdot h)$ time ($O(n^2)$ on skewed trees). Two-pointer iteration visits each node at most once in **$O(n)$ time**.

### 3. Data Structure Design
Inside `TreeArena`:
- **Approach 1 (Inorder Flatten + Two Pointers):** Stores sorted `vals[]` ($O(n)$ space), squeezes `l = 0, r = n - 1`.
- **Approach 2 (Dual Stack BST Iterators, $O(h)$ Space):**
  - `BSTIterator fwd` walks left-to-right (`pushLeftSpine(u)`), yielding smallest-next values.
  - `BSTIterator bwd` walks right-to-left (`pushRightSpine(u)`), yielding largest-previous values.
  - Squeeze `lo = fwd.next()`, `hi = bwd.next()` while `lo < hi`!

### 4. Algorithm Blueprint (Dual Stack Iterators)
1. If `root == -1`, return `false`.
2. Initialize `fwd` at `root` (ascending) and `bwd` at `root` (descending).
3. Pop `lo = fwd.step()` and `hi = bwd.step()`.
4. While `lo < hi`:
   - `sum = lo + hi`.
   - If `sum == k`, return `true`.
   - If `sum < k`, advance `lo = fwd.step()`.
   - Else advance `hi = bwd.step()`.
5. Return `false`.

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Inorder Flatten + Two Pointers** | $O(n)$ | $O(n)$ vector | Dump full inorder, then `l++` / `r--` | Very straightforward; stores all $n$ keys |
| **Dual Stack BST Iterators** | **$O(n)$** | **$O(h)$** stacks | Lazy ascending & descending spine stacks | Optimal $O(h)$ space with zero `unordered_set` and early exit! |

---

## Step-by-Step Dry-Run Trace (`k = 9` on `[5, 3, 6, 2, 4, null, 7]`)

| Step | `lo` (`fwd`) | `hi` (`bwd`) | `lo + hi` vs `9` | Action |
| :---: | :---: | :---: | :---: | :--- |
| 1 | `2` | `7` | `2 + 7 == 9` | **Return `true`!** |

*(Or for `k = 10`: `2+7=9 < 10` $\to$ `lo=3`; `3+7=10` $\to$ `true`!)*

---

## Edge Cases & Common Pitfalls

1. **Using the same node twice (`k = 2 * x`):** Stopping the loop at `lo < hi` ensures distinct elements (in a valid unique-key BST, `lo == hi` occurs iff both iterators point to the same node).
2. **Single-node or empty tree:** Returns `false` (`lo == hi` on single node immediately exits `while (lo < hi)`).
3. **Integer overflow on extreme values:** Cast `long long sum = (long long)lo + hi` if keys approach `INT_MIN`/`INT_MAX`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [14-two-sum-iv-input-is-a-bst.cpp](14-two-sum-iv-input-is-a-bst.cpp) — tests both `findTargetFlatten` and `findTargetDualIterators`.
- **Pure Raw-Array C++ (Zero STL):** [14-two-sum-iv-input-is-a-bst-array.cpp](14-two-sum-iv-input-is-a-bst-array.cpp) — runs both solutions on `RawTree` and raw `int` iterator stacks.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — each stack pushes and pops each node at most once.
- **Space Complexity:** $O(n)$ for Flatten; **$O(h)$** for Dual Stack Iterators.
