# 12. Range Sum of BST (LeetCode #938)

- **Difficulty:** Easy
- **Pattern:** BST Directional Pruning Stack DFS ($O(h + k)$)
- **Reference:** [LeetCode 938 — Range Sum of BST](https://leetcode.com/problems/range-sum-of-bst/)

---

## Problem Statement

Given the `root` node of a binary search tree and two integers `low` and `high`, return the **sum of values** of all nodes with a value in the inclusive range `[low, high]`.

### Examples

```text
Example 1:
        10
       /  \
      5    15
     / \     \
    3   7     18
low = 7, high = 15 -> Output: 32  (7 + 10 + 15 = 32)

Example 2:
low = 6, high = 10 -> Output: 17  (7 + 10 = 17)
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
We are summing keys within `[low, high]` inside a **BST**. Whenever `val[u] <= low`, the entire `left[u]` subtree contains keys `< low` and can be **skipped completely**; whenever `val[u] >= high`, the entire `right[u]` subtree can be skipped!

### 2. Brute Force Bottleneck
Walking all $n$ nodes blindly ignores BST ordering and visits $O(n)$ nodes even if `[low, high]` contains a single leaf. Pruning subtrees outside `[low, high]` visits only $O(h + k)$ nodes where $k$ is the number of matching keys.

### 3. Data Structure Design
Inside `TreeArena`:
- **Full Inorder Traversal:** Visits every node, adding `t.val[u]` when `low <= t.val[u] <= high`.
- **Pruned Iterative Stack BST DFS:** Uses an explicit `stack<int>` pushing `left[u]` only when `t.val[u] > low` and `right[u]` only when `t.val[u] < high`.

### 4. Algorithm Blueprint
1. Push `root` onto stack (if `!= -1`).
2. While stack non-empty:
   - Pop `u`.
   - If `low <= t.val[u] && t.val[u] <= high`, add `t.val[u]` to `sum`.
   - If `t.val[u] > low && t.left[u] != -1`, push `t.left[u]`.
   - If `t.val[u] < high && t.right[u] != -1`, push `t.right[u]`.

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Full Inorder Traversal** | $O(n)$ | $O(h)$ stack | Visit every node; filter `[low, high]` | Simple, but wastes time on irrelevant subtrees |
| **Pruned Iterative BST Stack DFS** | **$O(h + k)$** *(worst $O(n)$)* | $O(h)$ stack | Prune `left` when `val <= low`, `right` when `val >= high` | Optimal range pruning + zero recursion stack overflow |

---

## Step-by-Step Dry-Run Trace (`low = 7, high = 15` on `[10, 5, 15, 3, 7, null, 18]`)

| Popped `u` | In `[7, 15]`? | `sum` | Children Pushed | Pruned Branch |
| :---: | :---: | :---: | :--- | :--- |
| `10` | Yes (`+10`) | `10` | `5` (`10 > 7`), `15` (`10 < 15`) | None |
| `15` | Yes (`+15`) | `25` | *(none: `15 >= 15`, `left = -1`)* | **`18` pruned!** |
| `5` | No | `25` | `7` (`5 < 15`) | **`3` pruned (`5 <= 7`)!** |
| `7` | Yes (`+7`) | **`32`** | *(none)* | — |

---

## Edge Cases & Common Pitfalls

1. **Inclusive bounds (`low == val` or `val == high`):** Use strict `t.val[u] > low` before descending left (if `val[u] == low`, every node in `left[u]` is `< low` in a unique BST) and `t.val[u] < high` before descending right.
2. **Empty tree (`root == -1`):** Returns `0`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [12-range-sum-of-bst.cpp](12-range-sum-of-bst.cpp) — tests both `rangeSumInorder` and `rangeSumPrunedStack`.
- **Pure Raw-Array C++ (Zero STL):** [12-range-sum-of-bst-array.cpp](12-range-sum-of-bst-array.cpp) — runs both solutions on `RawTree` and a raw `int` array stack.

---

## Time & Space Complexity

- **Time Complexity:** $O(h + k)$ for Pruned Stack DFS ($O(n)$ if all nodes lie in `[low, high]`).
- **Space Complexity:** $O(h)$ stack space.
