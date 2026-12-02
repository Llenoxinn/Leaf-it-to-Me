# 10. Subtree of Another Tree (LeetCode #572)

- **Difficulty:** Easy
- **Pattern:** Structural Match DFS ($O(m \cdot n)$) / Null-Delimited Preorder Serialization + KMP ($O(m + n)$)
- **Reference:** [LeetCode 572 — Subtree of Another Tree](https://leetcode.com/problems/subtree-of-another-tree/)

---

## Problem Statement

Given the roots of two binary trees `root` and `subRoot`, return `true` if there is a subtree of `root` with the **exact same structure and node values** as `subRoot`, and `false` otherwise. (A subtree of `root` consists of a node in `root` and **all** of its descendants.)

### Examples

```text
Example 1 (Match):
root:        3             subRoot:    4
            / \                       / \
           4   5                     1   2
          / \
         1   2
Output: true

Example 2 (Trap! Extra child 0):
root:        3             subRoot:    4
            / \                       / \
           4   5                     1   2
          / \
         1   2
            /
           0
Output: false  (node 2 in root has child 0, so it is NOT identical to subRoot!)
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Asking whether one entire subtree matches `subRoot` suggests checking `isSameTree(u, subRoot)` at every node `u` of `root` $\rightarrow$ **Nested Structural DFS**. Can we remove the quadratic $O(m \cdot n)$ worst case? Yes — serialize both trees uniquely with null markers and run **KMP substring/subarray matching** in **$O(m + n)$**!

### 2. Brute Force Bottleneck
Comparing `isSameTree` at every vertex of `root` degrades to $O(|root| \cdot |subRoot|)$ when every node in `root` matches most of `subRoot` before differing at the bottom. Preorder encoding with explicit null sentinels converts exact tree-subtree matching into exact contiguous array/string pattern matching.

### 3. Data Structure Design
- **DFS Approach:** `TreeArena` runs `isSameTree(r, u, s, subRoot)` whenever `r.val[u] == s.val[subRoot]`, recursing on `left[u]` and `right[u]`.
- **Serialization + KMP ($O(m + n)$):** Preorder encodes every node as `^val,` and every null `-1` as `#,` (or in raw-array mode, a `Tok { bool isNull; int val; }` sequence!). Because `^12,#,#,` cannot match `^2,#,#,`, KMP finds any exact subtree in linear time!

### 4. Algorithm Blueprint (Serialization + KMP)
1. Preorder serialize `root` into sequence `text` (`^val,` / `#,`) and `subRoot` into `pat`.
2. Build the KMP `lps` (longest proper prefix-suffix) array over `pat` in $O(m)$.
3. Scan `text` against `pat` with `lps` in $O(n)$. Any full match guarantees an identical subtree!

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive DFS + `isSameTree`** | $O(m \cdot n)$ | $O(h_1 + h_2)$ stack | Run structural equality at every candidate root | Minimal code; quadratic when trees repeat identical values |
| **Null-Delimited Preorder + KMP** | **$O(m + n)$** | $O(m + n)$ stream + `lps` | Unique preorder token sequence + linear KMP | Strict linear worst-case time; extra $O(m + n)$ serialization buffer |

---

## Step-by-Step Dry-Run Trace (Example 2 Trap)

| Tree | Preorder Token Sequence | Result |
| :--- | :--- | :--- |
| `root` | `^3,^4,^1,#,#,^2,^0,#,#,#,^5,#,#,` | — |
| `subRoot` | `^4,^1,#,#,^2,#,#,` | Does `subRoot` appear contiguously inside `root`? **No (`^0` breaks match)** $\to$ `false` |

---

## Edge Cases & Common Pitfalls

1. **Substring prefix bug (`[12]` vs `[2]`):** Without start delimiters like `^`, `"12,#,#,"` falsely contains `"2,#,#,"`! Always prefix every value token (e.g., `^`) or compare typed `Tok` structs.
2. **Extra descendants below leaves:** Notice in Example 2, `2` has left child `0`, which breaks `isSameTree` and inserts `^0` before `#,#`, returning `false` properly.
3. **Empty `subRoot`:** Any `-1` subtree matches `-1` (`true`).

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [10-subtree-of-another-tree.cpp](10-subtree-of-another-tree.cpp) — tests both `isSubtreeDFS` and `isSubtreeKMP` (including the `[12]` vs `[2]` trap and Example 2 extra-child trap).
- **Pure Raw-Array C++ (Zero STL):** [10-subtree-of-another-tree-array.cpp](10-subtree-of-another-tree-array.cpp) — uses `RawTree` and KMP over `Tok` token arrays (zero `<string>`, zero `<vector>`).

---

## Time & Space Complexity

- **Time Complexity:** $O(m \cdot n)$ for DFS; **$O(m + n)$** worst-case for Serialization + KMP.
- **Space Complexity:** $O(h_1)$ stack for DFS; $O(m + n)$ for KMP sequences.
