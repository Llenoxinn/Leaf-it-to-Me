# 06. Same Tree (LeetCode #100)

- **Difficulty:** Easy
- **Pattern:** Simultaneous Structural & Value DFS / Paired-Queue BFS
- **Reference:** [LeetCode 100 — Same Tree](https://leetcode.com/problems/same-tree/)

---

## Problem Statement

Given the roots of two binary trees `p` and `q`, return `true` if they are **structurally identical** and every corresponding pair of nodes has the **same value**, and `false` otherwise.

### Examples

```text
Example 1:
p:   1          q:   1           -> true
    / \             / \
   2   3           2   3

Example 2:
p:   1          q:   1           -> false (left vs right child differs!)
    /                 \
   2                   2

Example 3:
p:   1          q:   1           -> false
    / \             / \
   2   1           1   2
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Comparing two trees node-by-node for both shape and values means advancing two cursors together in lockstep $\rightarrow$ **Simultaneous Top-Down DFS** or **Paired-Queue BFS**.

### 2. Brute Force Bottleneck
Serializing both trees with null sentinels into full arrays/strings first requires $O(n + m)$ extra memory and cannot exit early on the very first mismatch at the root. Lockstep traversal stops immediately upon spotting a shape or value mismatch.

### 3. Data Structure Design
Using separate `TreeArena` instances `a` and `b`:
- Recursive DFS compares `(a, p, b, q)`.
- Iterative BFS pushes paired indices `(pIdx, qIdx)` into a queue so skewed trees cannot overflow the call stack.

### 4. Algorithm Blueprint
1. If `p == -1 && q == -1`, return `true`.
2. If `p == -1 || q == -1`, return `false` (structural mismatch).
3. If `a.val[p] != b.val[q]`, return `false` (value mismatch).
4. Recursively verify `(a.left[p], b.left[q])` and `(a.right[p], b.right[q])`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive Lockstep DFS** | $O(\min(n, m))$ | $O(\min(h_1, h_2))$ stack | Simultaneous preorder comparison | Simplest 4-line recursion with early exit |
| **Iterative Paired-Queue BFS** | $O(\min(n, m))$ | $O(\min(w_1, w_2))$ queue | Enqueue `(p, q)` pairs level-by-level | Safe against call-stack overflow on deep skewed trees |

---

## Step-by-Step Dry-Run Trace (`p = [1, 2, 3]` vs `q = [1, null, 3]`)

| Step / Pair `(p, q)` | Null Check | Value Check | Action |
| :---: | :--- | :--- | :--- |
| `(1, 1)` | Both non-null | `1 == 1` | Push/recurse `(left[1]=2, left[1]=-1)` & `(right[1]=3, right[1]=3)` |
| `(2, -1)` | **Only one null** | — | **Early return `false`** |

---

## Edge Cases & Common Pitfalls

1. **Both empty (`p == -1 && q == -1`):** Returns `true`.
2. **One empty, one non-empty:** Must return `false` immediately before dereferencing/indexing `val`.
3. **Same inorder sequence, different structure:** `[1, 2]` (left child `2`) and `[1, null, 2]` (right child? Inorder differs, whereas `[1, 2(null, null), 1]` vs `[1, 1, 2]` or symmetric shapes with equal values can match one traversal without null markers!). Lockstep structural check handles shape directly.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [06-same-tree.cpp](06-same-tree.cpp) — tests both `isSameTreeDFS` and `isSameTreeBFS`.
- **Pure Raw-Array C++ (Zero STL):** [06-same-tree-array.cpp](06-same-tree-array.cpp) — uses `RawTree` and paired `RawQueue` with `#define MAX_NODES 1024`.

---

## Time & Space Complexity

- **Time Complexity:** $O(\min(n, m))$ — terminates on the first differing node.
- **Space Complexity:** $O(\min(h_1, h_2))$ for DFS; $O(\min(w_1, w_2))$ for BFS.
