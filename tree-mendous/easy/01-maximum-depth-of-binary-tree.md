# 01. Maximum Depth of Binary Tree (LeetCode #104)

- **Difficulty:** Easy
- **Pattern:** Bottom-Up Postorder DFS / Level-Order BFS
- **Reference:** [LeetCode 104 — Maximum Depth of Binary Tree](https://leetcode.com/problems/maximum-depth-of-binary-tree/)

---

## Problem Statement

Given the `root` of a binary tree, return its **maximum depth** — the number of **nodes** along the longest path from the root node down to the farthest leaf node. *(Note: LeetCode counts nodes so `depth(NULL) = 0`, whereas CMSC 123 edge-height uses `height(NULL) = -1` — always check which definition the prompt asks for!)*

### Examples
```text
Input:  root = [3, 9, 20, null, null, 15, 7]
        3
       / \
      9  20
        /  \
       15   7
Output: 3   (path 3 -> 20 -> 15 or 3 -> 20 -> 7)

Input:  root = []
Output: 0
```

---

## How to Approach This Problem

### Step 1: Spot the Trigger
Any question asking for **"depth"**, **"height"**, or **"longest root-to-leaf path"** depends directly on the answers of `root->left` and `root->right` $\rightarrow$ **Bottom-Up Postorder DFS**.

### Step 2: Recurrence Relation
- **Base case:** If `root == NULL`, depth is `0`.
- **Recursive step:** `maxDepth(root) = 1 + max(maxDepth(root->left), maxDepth(root->right))`.

### Step 3: BFS Alternative (Iterative)
Use a queue and count how many **layers** you process (`levelSize = q.size()` per while-loop iteration). Great if you want to avoid recursion stack overflow on skewed trees.

---

## Dry-Run Trace (`[3, 9, 20, null, null, 15, 7]`)

| Call | `left` Depth | `right` Depth | Returned `1 + max(L, R)` |
| :--- | :---: | :---: | :---: |
| `maxDepth(9)` | `0` | `0` | `1` |
| `maxDepth(15)` | `0` | `0` | `1` |
| `maxDepth(7)` | `0` | `0` | `1` |
| `maxDepth(20)` | `1` | `1` | `2` |
| `maxDepth(3)` | `1` | `2` | **`3`** |

---

## Edge Cases & Pitfalls
1. **Empty tree (`root == NULL`):** Must return `0` (not `-1` in LeetCode's node-count convention).
2. **Skewed tree (linked list of $n$ nodes):** Recursion depth is $O(n)$, not $O(\log n)$.

---

## Complexity
- **Time:** $O(n)$ — visits every node once.
- **Space:** $O(h)$ recursion stack for DFS ($O(n)$ worst-case skewed, $O(\log n)$ balanced); $O(w) \le O(n)$ queue space for BFS.

---

## Implementation
- **C++ Solution:** [01-maximum-depth-of-binary-tree.cpp](01-maximum-depth-of-binary-tree.cpp)
