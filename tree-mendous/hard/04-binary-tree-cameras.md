# 04. Binary Tree Cameras (LeetCode #968)

- **Difficulty:** Hard
- **Pattern:** Greedy Bottom-Up 3-State Postorder DP
- **Reference:** [LeetCode 968 — Binary Tree Cameras](https://leetcode.com/problems/binary-tree-cameras/)

---

## Problem Statement

Each camera placed at a binary tree node monitors **itself, its parent, and its immediate children**. Return the **minimum number of cameras** needed to monitor every node in the tree.

### Example
```text
      0
     /
    0  <-- 1 camera covers root, itself, and both leaves!
   / \
  0   0
Output: 1
```

---

## How to Approach This Problem

### Greedy Bottom-Up Insight
Never place a camera on a **leaf** if you can place it on its **parent** instead — the parent covers the leaf, itself, the sibling, AND the grandparent!
Assign every node one of **3 postorder states**:
- **`0` (`NEEDS_COVER`):** Not covered yet; parent **must** place a camera!
- **`1` (`HAS_CAMERA`):** Camera installed here; parent is now covered!
- **`2` (`COVERED`):** Already covered by a child (or `NULL` base case!).

### Postorder Transition
1. `if (n == NULL) return 2;` (`NULL` does not need a camera and has no camera).
2. `int L = dfs(n->left, cams); int R = dfs(n->right, cams);`
3. If `L == 0 || R == 0`: install camera here (`cams++`) and return `1`.
4. Else if `L == 1 || R == 1`: covered by a child $\rightarrow$ return `2`.
5. Else (`L == 2 && R == 2`): neither child has a camera $\rightarrow$ return `0` (`NEEDS_COVER`).
6. **Root edge case:** If `dfs(root, cams) == 0`, add one final camera (`cams++`)!

---

## Complexity
- **Time:** $O(n)$ — single postorder pass.
- **Space:** $O(h)$ recursion stack.

---

## Implementation
- **C++ Solution:** [04-binary-tree-cameras.cpp](04-binary-tree-cameras.cpp)
