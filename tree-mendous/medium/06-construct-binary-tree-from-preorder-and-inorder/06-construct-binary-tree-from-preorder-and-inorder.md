# 06. Construct Binary Tree from Preorder & Inorder Traversal (LeetCode #105)

- **Difficulty:** Medium
- **Pattern:** Divide & Conquer Construction / Stop-Boundary $O(n)$ DFS (Zero Map!)
- **Reference:** [LeetCode 105 — Construct Binary Tree from Preorder and Inorder Traversal](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/)

---

## Problem Statement

Given two integer arrays `preorder` and `inorder` where `preorder` is the preorder traversal of a binary tree and `inorder` is the inorder traversal of the same tree (with **unique** values), reconstruct and return the binary tree.

### Examples

```text
Example 1:
Input:  preorder = [3, 9, 20, 15, 7], inorder = [9, 3, 15, 20, 7]
Output:       3
             / \
            9  20
              /  \
             15   7

Example 2:
Input:  preorder = [-1], inorder = [-1]
Output: -1
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Preorder gives the **root first** (`Root -> Left -> Right`), while Inorder separates what goes to the **left vs. right** of that root (`Left -> Root -> Right`). Combining both reconstructs any unique-value tree uniquely.

### 2. Brute Force Bottleneck
Linearly scanning `inorder[inL..inR]` to locate `rootVal` takes $O(n)$ per recursive call, giving $O(n^2)$ on a left-skewed tree. Instead of reaching for `unordered_map` (banned by our strict zero-STL-map rule!), we can pass a **stop-boundary value** to eliminate the inorder scan altogether and achieve **$O(n)$ time with $O(h)$ space**!

### 3. Data Structure Design
Inside `TreeArena`:
- **Approach 1 (Linear Inorder Scan D&C):** Explicit index slice `[inL, inR]` with a linear scan inside `[inL, inR]`.
- **Approach 2 (Stop-Boundary DFS, $O(n)$ Time & Zero Map):** Advances two global-free cursors `preIdx` and `inIdx`. When building `left[root]`, recursion stops as soon as `inorder[inIdx] == val[root]`, advancing `inIdx` past `root` so `right[root]` can immediately continue reading `inorder`!

### 4. Algorithm Blueprint (Stop-Boundary DFS)
1. If `preIdx >= n`, return `-1`.
2. If `hasStop && inorder[inIdx] == stopVal`: consume the stop node (`inIdx++`) and return `-1`.
3. Create node `u = t.newNode(preorder[preIdx++])`.
4. `t.left[u] = buildStop(..., true, t.val[u])` (left subtree stops when `inorder[inIdx]` hits `t.val[u]`).
5. `t.right[u] = buildStop(..., hasStop, stopVal)` (right subtree inherits parent's stop boundary).
6. Return `u`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space (Aux) | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Divide & Conquer (Linear Inorder Scan)** | $O(n^2)$ worst / $O(n \log n)$ avg | $O(h)$ stack | Scan `[inL..inR]` for `preorder[preIdx]` | Simple slice reasoning, $O(n^2)$ on left-skewed trees |
| **Stop-Boundary Cursor DFS** | **$O(n)$** | **$O(h)$** stack | Pass ancestor `stopVal` instead of scanning or hashing | Optimal $O(n)$ time and $O(h)$ space with **zero** hash maps! |

---

## Step-by-Step Dry-Run Trace (`pre = [3, 9, 20, 15, 7], in = [9, 3, 15, 20, 7]`)

| Call `(preIdx, inIdx, stop)` | Action | Next `preIdx`, `inIdx` |
| :--- | :--- | :--- |
| `(0, 0, none)` | Build root `3`; recurse left with `stop = 3` | `preIdx=1, inIdx=0` |
| `(1, 0, stop=3)` | Build `9`; recurse left with `stop = 9` | `preIdx=2, inIdx=0` |
| `(2, 0, stop=9)` | `in[0] == 9 == stop` $\rightarrow$ advance `inIdx`, return `-1` | `preIdx=2, inIdx=1` |
| `(2, 1, stop=3)` | Right of `9`: `in[1] == 3 == stop` $\rightarrow$ advance `inIdx`, return `-1` | `preIdx=2, inIdx=2` |
| `(2, 2, none)` | Right of `3`: build `20`, then `15` (left), `7` (right) | `preIdx=5, inIdx=5` |

---

## Edge Cases & Common Pitfalls

1. **Right-skewed vs. Left-skewed trees:** Linear D&C hits $O(n^2)$ on left-skewed inputs, while Stop-Boundary DFS stays strictly $O(n)$ regardless of skew.
2. **Preorder cursor MUST be passed by reference (`int &preIdx`):** If passed by value, right subtrees reuse indices already consumed by left subtrees!
3. **Empty input:** Returns `-1`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [06-construct-binary-tree-from-preorder-and-inorder.cpp](06-construct-binary-tree-from-preorder-and-inorder.cpp) — tests both `buildTreeLinear` and `buildTreeStopBoundary` (no `unordered_map`!) on balanced, left-skewed, right-skewed, and single-node trees.
- **Pure Raw-Array C++ (Zero STL):** [06-construct-binary-tree-from-preorder-and-inorder-array.cpp](06-construct-binary-tree-from-preorder-and-inorder-array.cpp) — runs both builders on `RawTree` and raw integer arrays.

---

## Time & Space Complexity

- **Time Complexity:** **$O(n)$** for Stop-Boundary DFS (every node constructed once and every inorder position visited once); $O(n^2)$ worst-case for Linear Scan D&C.
- **Space Complexity:** **$O(h)$** recursion stack (zero $O(n)$ hash map needed!).
