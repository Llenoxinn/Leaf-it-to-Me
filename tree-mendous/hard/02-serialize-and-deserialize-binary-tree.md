# 02. Serialize and Deserialize Binary Tree (LeetCode #297)

- **Difficulty:** Hard
- **Pattern:** Preorder Traversal with `#` Null-Sentinel Encoding
- **Reference:** [LeetCode 297 — Serialize and Deserialize Binary Tree](https://leetcode.com/problems/serialize-and-deserialize-binary-tree/)

---

## Problem Statement

Design an algorithm to **serialize** a binary tree into a string and **deserialize** that string back into the exact original tree structure (including duplicates and negative numbers).

### Example
```text
        1
       / \
      2   3
         / \
        4   5
Serialized (preorder): "1,2,#,#,3,4,#,#,5,#,#"
```

---

## How to Approach This Problem

### Why Null Sentinels (`#`) Remove Ambiguity
Normally preorder alone cannot reconstruct a tree without inorder. **Recording every `NULL` child as `#`** uniquely fixes the exact structure in a single preorder pass!
- **Serialize:** Visit `Root -> Left -> Right`; emit `to_string(n->val)` or `"#"` for `NULL`, separated by commas.
- **Deserialize:** Read tokens sequentially with an advancing cursor `idx`:
  - If `tokens[idx++] == "#"`, return `NULL`.
  - Otherwise create `new TreeNode(stoi(tok))`, recursively attach `left` then `right`!

---

## Complexity
- **Time:** $O(n)$ for both serialize and deserialize ($2n + 1$ tokens total).
- **Space:** $O(n)$ for the serialized string + $O(h)$ recursion stack.

---

## Implementation
- **C++ Solution:** [02-serialize-and-deserialize-binary-tree.cpp](02-serialize-and-deserialize-binary-tree.cpp)
