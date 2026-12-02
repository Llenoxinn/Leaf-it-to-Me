# 10. Insert into a Binary Search Tree (LeetCode #701)

- **Difficulty:** Medium
- **Pattern:** BST Directional Insertion ($O(h)$ Time, $O(1)$ Space Iterative)
- **Reference:** [LeetCode 701 — Insert into a Binary Search Tree](https://leetcode.com/problems/insert-into-a-binary-search-tree/)

---

## Problem Statement

You are given the `root` of a Binary Search Tree (BST) and a new integer `val` (guaranteed not to exist in the BST). Insert `val` into the BST and return the root of the updated BST.

### Examples

```text
Example 1:
        4                              4
       / \        insert(5) ->        / \
      2   7                          2   7
     / \                            / \ /
    1   3                          1  3 5

Example 2:
Input:  root = [], val = 5
Output: 5
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Inserting a new key into an unbalanced BST never requires rotating existing internal nodes: simply walk down from the root comparing `val` against `t.val[curr]` until hitting an empty child slot (`-1`), and attach the new leaf there!

### 2. Brute Force Bottleneck
Extracting inorder values, inserting in sorted order, and rebuilding wastes $O(n)$ time and memory. Directional descent touches only a single root-to-leaf path in $O(h)$ time.

### 3. Data Structure Design
Inside `TreeArena`:
- **Recursive BST Insert:** Assigns `t.left[u] = insertRec(...)` or `t.right[u] = insertRec(...)`, returning `t.newNode(val)` on `-1`.
- **Iterative BST Insert ($O(1)$ Space):** Tracks `curr` and `prev` (parent), attaches `node = t.newNode(val)` onto `prev`'s left or right, and avoids call-stack allocation entirely.

### 4. Algorithm Blueprint (Iterative)
1. Allocate `node = t.newNode(val)`.
2. If `root == -1`, return `node`.
3. Walk `curr = root, prev = -1` descending left when `val < t.val[curr]` and right otherwise.
4. Attach `node` to `t.left[prev]` or `t.right[prev]`, and return `root`.

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive BST Insert** | $O(h)$ | $O(h)$ call stack | Return newly attached subtree root | Concise 6-line code; stack grows to $O(n)$ on skewed trees |
| **Iterative BST Insert** | **$O(h)$** | **$O(1)$** aux | Track `prev` parent until `curr == -1` | Zero call-stack overhead; optimal $O(1)$ auxiliary space |

---

## Step-by-Step Dry-Run Trace (`insert(5)` on `[4, 2, 7, 1, 3]`)

| Step | `curr` | `prev` | Comparison | Action |
| :---: | :---: | :---: | :--- | :--- |
| 1 | `4` | `-1` | `5 > 4` | `prev = 4`, `curr = 7` |
| 2 | `7` | `4` | `5 < 7` | `prev = 7`, `curr = -1` |
| 3 | `-1` | `7` | `5 < 7` | Attach **`t.left[7] = node(5)`** |

---

## Edge Cases & Common Pitfalls

1. **Empty tree (`root == -1`):** New node becomes the root and must be returned!
2. **Duplicate check:** Although LC #701 guarantees `val` is fresh, real-world BSTs (and our `ArrayBST`) guard `if (val == t.val[curr]) return;` before allocating.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [10-insert-into-a-binary-search-tree.cpp](10-insert-into-a-binary-search-tree.cpp) — tests both `insertBSTRecursive` and `insertBSTIterative`, verifying the resulting inorder is sorted and BST-valid.
- **Pure Raw-Array C++ (Zero STL):** [10-insert-into-a-binary-search-tree-array.cpp](10-insert-into-a-binary-search-tree-array.cpp) — runs both on `RawTree`.

---

## Time & Space Complexity

- **Time Complexity:** $O(h)$ ($O(\log n)$ balanced, $O(n)$ worst-case skewed).
- **Space Complexity:** $O(h)$ for recursive; **$O(1)$** auxiliary space for iterative insertion.
