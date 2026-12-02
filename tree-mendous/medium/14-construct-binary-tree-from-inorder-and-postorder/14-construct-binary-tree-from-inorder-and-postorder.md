# 14. Construct Binary Tree from Inorder & Postorder Traversal (LeetCode #106)

- **Difficulty:** Medium
- **Pattern:** Divide & Conquer Construction / Reverse Stop-Boundary $O(n)$ DFS (Zero Map!)
- **Reference:** [LeetCode 106 — Construct Binary Tree from Inorder and Postorder Traversal](https://leetcode.com/problems/construct-binary-tree-from-inorder-and-postorder-traversal/)

---

## Problem Statement

Given two integer arrays `inorder` and `postorder` where `inorder` is the inorder traversal of a binary tree and `postorder` is the postorder traversal of the same tree (with **unique** values), reconstruct and return the binary tree.

### Examples

```text
Example 1:
Input:  inorder = [9, 3, 15, 20, 7], postorder = [9, 15, 7, 20, 3]
Output:       3
             / \
            9  20
              /  \
             15   7

Example 2:
Input:  inorder = [-1], postorder = [-1]
Output: -1
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Postorder visits `Left -> Right -> Root`, so reading `postorder` **backwards** gives **`Root -> Right -> Left`**! That is the exact mirror of Preorder + Inorder (LC #105): pick the root from `postorder[postIdx--]`, split `inorder`, and ALWAYS build **`right` before `left`**!

### 2. Brute Force Bottleneck
Linearly scanning `inorder[inL..inR]` per node takes $O(n^2)$ on skewed trees. Instead of using `unordered_map` (banned!), passing an ancestor **stop-boundary** while scanning `inIdx` and `postIdx` backwards achieves **$O(n)$ time and $O(h)$ space** with zero hash maps!

### 3. Data Structure Design
Inside `TreeArena`:
- **Approach 1 (Linear Scan D&C):** Slices `inorder[inL..inR]`, decrementing `postIdx`, building `right` (`[mid+1..inR]`) before `left` (`[inL..mid-1]`).
- **Approach 2 (Reverse Stop-Boundary DFS, $O(n)$ Time & Zero Map):** Moves `postIdx` and `inIdx` from `n - 1` down to `0`. Building `right[u]` stops when `inorder[inIdx] == val[u]`, decrements `inIdx`, then `left[u]` continues downward until hitting parent's `stopVal`!

### 4. Algorithm Blueprint (Reverse Stop-Boundary)
1. If `postIdx < 0`, return `-1`.
2. If `hasStop && inorder[inIdx] == stopVal`: decrement `inIdx` and return `-1`.
3. Create `u = t.newNode(postorder[postIdx--])`.
4. `t.right[u] = buildRevStop(..., true, t.val[u])` (**MUST build `right` first!**).
5. `t.left[u] = buildRevStop(..., hasStop, stopVal)`.
6. Return `u`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space (Aux) | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Divide & Conquer (Linear Scan)** | $O(n^2)$ worst | $O(h)$ stack | Linear scan for `postorder[postIdx]` | Simple slice reasoning, $O(n^2)$ on right-skewed trees |
| **Reverse Stop-Boundary DFS** | **$O(n)$** | **$O(h)$** stack | Walk `inIdx`/`postIdx` backwards with `stopVal` | Optimal $O(n)$ time and $O(h)$ space with **zero** hash map |

---

## Step-by-Step Dry-Run Trace (`in = [9, 3, 15, 20, 7], post = [9, 15, 7, 20, 3]`)

| Call `(inIdx, postIdx, stop)` | Action | Next `inIdx`, `postIdx` |
| :---: | :--- | :--- |
| `(4, 4, none)` | Build root `3`; recurse **right** with `stop = 3` | `inIdx=4, postIdx=3` |
| `(4, 3, stop=3)` | Build `20`; recurse **right** (`7`), then **left** (`15`) | `inIdx=1, postIdx=0` |
| `(1, 0, stop=3)` | `in[1] == 3 == stop` $\rightarrow$ `inIdx--`, return `-1` | `inIdx=0, postIdx=0` |
| `(0, 0, none)` | Left of `3`: build `9`; `postIdx = -1` finishes! | `postIdx = -1` |

---

## Edge Cases & Common Pitfalls

1. **Building `left` before `right`:** Reading `postorder` backwards visits `Root -> Right -> Left`. Building `left` first assigns right-subtree values to the wrong side!
2. **Checking `postIdx < 0` BEFORE checking `in[inIdx] == stopVal`:** When `postIdx` reaches `-1`, `inIdx` may not need further decrements because the entire tree is complete; putting `if (postIdx < 0) return -1;` first avoids out-of-bounds reads on `in[-1]`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [14-construct-binary-tree-from-inorder-and-postorder.cpp](14-construct-binary-tree-from-inorder-and-postorder.cpp) — verifies both `buildInPostLinear` and `buildInPostStopBoundary` (no `unordered_map`!) via preorder check.
- **Pure Raw-Array C++ (Zero STL):** [14-construct-binary-tree-from-inorder-and-postorder-array.cpp](14-construct-binary-tree-from-inorder-and-postorder-array.cpp) — runs both builders on `RawTree`.

---

## Time & Space Complexity

- **Time Complexity:** **$O(n)$** for Reverse Stop-Boundary DFS; $O(n^2)$ worst-case for Linear Scan D&C.
- **Space Complexity:** **$O(h)$** recursion stack.
