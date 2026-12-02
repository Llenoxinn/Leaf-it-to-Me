# 05. Delete Node in a BST (LeetCode #450)

- **Difficulty:** Medium
- **Status:** Solved on LeetCode (`Acetylsphae`)
- **Pattern:** 3-Case BST Deletion + Inorder Successor Replacement
- **Reference:** [LeetCode 450 — Delete Node in a BST](https://leetcode.com/problems/delete-node-in-a-bst/)

---

## Problem Statement

Given a root node reference of a BST and a `key`, delete the node with the given key in the BST and return the (possibly updated) root.

### Examples

```text
        5                             5
       / \                           / \
      3   6     delete(3) ->        4   6
     / \   \                       /     \
    2   4   7                     2       7

Then delete(5) ->
        6
       / \
      4   7
     /
    2
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Removing a key while preserving the BST ordering invariant breaks cleanly into finding the target in $O(h)$ and applying the classic **3 structural deletion cases**.

### 2. Brute Force Bottleneck
Extracting the entire tree inorder, erasing `key`, and rebuilding takes $O(n)$ time and $O(n)$ extra memory. Local pointer/index rewiring with the inorder successor preserves the tree in $O(h)$ time.

### 3. Data Structure Design
Inside `TreeArena`:
- **Recursive 3-Case Delete:** Returns updated subtree root index cleanly.
- **Iterative Parent-Tracked Delete ($O(1)$ Space):** Walks down tracking `parent`, swaps values with inorder successor if both children exist (reducing Case 3 to Case 1/2), and splices `parent`'s child link directly in $O(1)$ extra space.

### 4. Algorithm Blueprint
Once target `curr` is found:
1. **Case 1 (Leaf):** Replace `curr` with `-1`.
2. **Case 2 (One Child):** Bypass `curr` with its sole non-`-1` child.
3. **Case 3 (Two Children):** Walk `succ = t.right[curr]` all the way left to find the smallest key in the right subtree, copy `t.val[curr] = t.val[succ]`, and delete `succ` (which has no left child, so it is strictly Case 1 or Case 2!).

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive 3-Case BST Delete** | $O(h)$ | $O(h)$ call stack | Return updated child indices on unwind | Very concise; stack grows with tree height $h$ |
| **Iterative Parent-Tracked Delete** | $O(h)$ | $O(1)$ | Track `parent` during search & successor descent | Optimal $O(1)$ auxiliary space with single pass down |

---

## Step-by-Step Dry-Run Trace (`delete(5)` on `[2, 4, 5, 6, 7]`)

| Step | Action | Resulting Structure |
| :---: | :--- | :--- |
| 1 | Target `curr = 5` has `left = 4` and `right = 6` (Case 3) | Find min in right subtree |
| 2 | Successor `succ = 6` (`left[6] = -1`) | Copy `val[5] = 6` |
| 3 | Reassign `curr = 6, parent = 5` (Case 2: right child `7`) | `right[5] = 7`, root value is `6` |

---

## Edge Cases & Common Pitfalls

1. **Key not found:** Return `root` unchanged without crashing.
2. **Deleting the root itself (`parent == -1`):** Update and return the new root index cleanly.
3. **Case 3 recursive trap:** After copying `succ->val`, recursively calling `deleteNode(t, t.right[u], t.val[succ])` (or splicing `succ` with `succParent` iteratively) avoids leaving a duplicate key behind.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [05-delete-node-in-a-bst.cpp](05-delete-node-in-a-bst.cpp) — tests both `deleteNodeRecursive` and `deleteNodeIterative` on Cases 1, 2, 3, root deletion, single-node deletion, and missing keys.
- **Pure Raw-Array C++ (Zero STL):** [05-delete-node-in-a-bst-array.cpp](05-delete-node-in-a-bst-array.cpp) — verifies both on `RawTree`.

---

## Time & Space Complexity

- **Time Complexity:** $O(h)$ ($O(\log n)$ balanced, $O(n)$ skewed).
- **Space Complexity:** $O(h)$ for recursive; **$O(1)$** for iterative parent-tracked deletion.
