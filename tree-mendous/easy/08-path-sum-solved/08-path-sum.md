# 08. Path Sum (LeetCode #112)

- **Difficulty:** Easy
- **Status:** Solved on LeetCode (`Acetylsphae`)
- **Pattern:** Top-Down Preorder Remaining-Sum DFS
- **Reference:** [LeetCode 112 — Path Sum](https://leetcode.com/problems/path-sum/)

---

## Problem Statement

Given the `root` of a binary tree and an integer `targetSum`, return `true` if the tree has a **root-to-leaf** path whose node values sum to `targetSum`. A leaf is a node with no children.

### Examples

```text
Example 1:
        5
       / \
      4   8
     /   / \
    11  13  4
   /  \      \
  7    2      1
targetSum = 22 -> true   (5 + 4 + 11 + 2 = 22)

Example 2:
  1
 /
2
targetSum = 1 -> false   (1 is NOT a leaf!)

Example 3:
root = [], targetSum = 0 -> false
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Checking whether a **root-to-leaf** path hits a target sum means propagating state (remaining sum `rem = targetSum - val[u]`) from parent down to children $\rightarrow$ **Top-Down Preorder DFS** (recursive or explicit stack).

### 2. Brute Force Bottleneck
Collecting every root-to-leaf path vector and summing them at the end uses $O(n \cdot h)$ memory. Carrying a running remaining integer uses only $O(1)$ state per stack frame!

### 3. Data Structure Design
Using `TreeArena`:
- **Recursive DFS:** Passes `rem` down and checks leaf status (`t.left[u] == -1 && t.right[u] == -1`) before declaring a match.
- **Iterative Stack DFS:** Pushes `StackEntry { int u; int rem; }` onto an explicit stack to prevent recursion overflow on skewed trees.

### 4. Algorithm Blueprint
1. If `u == -1`, return `false`.
2. If `t.left[u] == -1 && t.right[u] == -1`, return `t.val[u] == rem`.
3. Otherwise return `hasPathSum(left, rem - val[u]) || hasPathSum(right, rem - val[u])`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive Preorder DFS** | $O(n)$ | $O(h)$ call stack | Decrement `targetSum` downward; verify leaf | Clean 6-line logic with short-circuit `||` |
| **Iterative `(node, rem)` Stack DFS** | $O(n)$ | $O(h)$ explicit stack | Push `(child, rem - val)` frames | Zero call-stack overflow risk on deep skewed trees |

---

## Step-by-Step Dry-Run Trace (`targetSum = 22`)

| Node | `rem` Entering | Action | Returned |
| :---: | :---: | :--- | :---: |
| `5` | `22` | Not leaf $\rightarrow$ recurse with `rem = 17` | `true` |
| `4` | `17` | Not leaf $\rightarrow$ recurse left with `rem = 13` | `true` |
| `11` | `13` | Not leaf $\rightarrow$ try `7` (`rem = 2`) and `2` (`rem = 2`) | `true` |
| `7` | `2` | Leaf: `7 == 2`? | `false` |
| `2` | `2` | Leaf: `2 == 2`? | **`true`** |

---

## Edge Cases & Common Pitfalls

1. **Null-base trap:** Writing `if (u == -1) return rem == 0;` is **WRONG**! On `1 -> left(2)` with `targetSum = 1`, `1`'s right child is `-1` with `rem = 0`, falsely returning `true` even though `1` is not a leaf.
2. **Empty tree with `targetSum = 0`:** Must return `false`.
3. **Negative node values:** Do **not** prune when `rem < 0` because downstream negative values can bring the sum back up!

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [08-path-sum.cpp](08-path-sum.cpp) — verifies both `hasPathSumDFS` and `hasPathSumIterative` across normal, negative-value, empty, and non-leaf traps.
- **Pure Raw-Array C++ (Zero STL):** [08-path-sum-array.cpp](08-path-sum-array.cpp) — uses `RawTree` and an explicit `PathFrame` array stack with `#define MAX_NODES 1024`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — each node visited at most once.
- **Space Complexity:** $O(h)$ recursion/explicit stack space.
