# 11. Search in a Binary Search Tree (LeetCode #700)

- **Difficulty:** Easy
- **Pattern:** BST Directional Pruning ($O(h)$ Search)
- **Reference:** [LeetCode 700 — Search in a Binary Search Tree](https://leetcode.com/problems/search-in-a-binary-search-tree/)

---

## Problem Statement

Given the `root` of a Binary Search Tree (BST) and an integer `val`, find the node in the BST whose value equals `val` and return the **subtree rooted with that node** (or `-1` / `null` if it does not exist).

### Examples

```text
        4
       / \
      2   7
     / \
    1   3

Example 1: val = 2 -> Output: node 2 (subtree [2, 1, 3])
Example 2: val = 5 -> Output: -1 / null
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Searching for a target key inside a **BST** exploits directional ordering: `key < val[curr]` eliminates the entire right half-tree, and `key > val[curr]` eliminates the entire left half-tree.

### 2. Brute Force Bottleneck
Searching both branches blindly like an unordered binary tree visits $O(n)$ nodes even when the target is one directional step away in $O(\log n)$!

### 3. Data Structure Design
Inside `TreeArena`:
- **Recursive BST Search:** Returns `curr` on match or tail-recurses into a single child.
- **Iterative BST Search ($O(1)$ Space):** Converts the single-branch tail recursion into a tight `while` loop using $O(1)$ auxiliary memory.

### 4. Algorithm Blueprint
1. Start `curr = root`.
2. While `curr != -1`:
   - If `t.val[curr] == target`, return `curr`.
   - `curr = (target < t.val[curr]) ? t.left[curr] : t.right[curr]`.
3. Return `-1`.

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive BST Search** | $O(h)$ | $O(h)$ stack | Tail-recurse left or right | Clean recursive formulation; uses $O(h)$ call frames |
| **Iterative BST Search** | **$O(h)$** | **$O(1)$** | Loop updating `curr` left/right | Optimal $O(1)$ space; immune to stack overflow on skewed BSTs |

---

## Step-by-Step Dry-Run Trace (`val = 2` on `[4, 2, 7, 1, 3]`)

| Step | `curr` | `val[curr]` | Comparison | Next |
| :---: | :---: | :---: | :--- | :--- |
| 1 | `4` | `4` | `2 < 4` | Go left (`2`) |
| 2 | `2` | `2` | `2 == 2` | **Return node `2`** |

---

## Edge Cases & Common Pitfalls

1. **Empty tree (`root == -1`):** Immediately returns `-1`.
2. **Target smaller than min or larger than max:** Walks down to `-1` and returns `-1`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [11-search-in-a-binary-search-tree.cpp](11-search-in-a-binary-search-tree.cpp) — tests both `searchBSTRecursive` and `searchBSTIterative`.
- **Pure Raw-Array C++ (Zero STL):** [11-search-in-a-binary-search-tree-array.cpp](11-search-in-a-binary-search-tree-array.cpp) — runs both on `RawTree`.

---

## Time & Space Complexity

- **Time Complexity:** $O(h)$ ($O(\log n)$ balanced, $O(n)$ skewed).
- **Space Complexity:** $O(h)$ for recursive; **$O(1)$** for iterative.
