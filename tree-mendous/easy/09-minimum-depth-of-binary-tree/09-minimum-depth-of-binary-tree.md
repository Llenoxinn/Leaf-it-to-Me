# 09. Minimum Depth of Binary Tree (LeetCode #111)

- **Difficulty:** Easy
- **Pattern:** Level-Order BFS Early Exit / Single-Child-Aware Postorder DFS
- **Reference:** [LeetCode 111 — Minimum Depth of Binary Tree](https://leetcode.com/problems/minimum-depth-of-binary-tree/)

---

## Problem Statement

Given a binary tree, find its **minimum depth** — the number of nodes along the shortest path from the root node down to the **nearest leaf node** (a node with no children).

### Examples

```text
Example 1:
        3
       / \
      9  20
        /  \
       15   7
Output: 2   (shortest root-to-leaf path is 3 -> 9)

Example 2 (Single-Child Skewed Trap!):
      2
       \
        3
         \
          4
           \
            5
             \
              6
Output: 5   (NOT 1! Node 2's left child is null, so 2 is NOT a leaf!)
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Asking for the **shortest path to any leaf** in an unweighted tree immediately points to **Level-Order BFS** — the very first leaf popped from the FIFO queue guarantees the globally minimum depth without exploring deeper levels!

### 2. Brute Force Bottleneck
A full DFS always visits all $n$ nodes even when a shallow leaf sits at depth 2 right next to a million-node right subtree. BFS stops the moment it hits the shallowest leaf.

### 3. Data Structure Design
Inside `TreeArena`:
- **Postorder DFS (with Single-Child Guard):** Must NOT blindly return `1 + min(lh, rh)` when one child is `-1` (null)! If `left == -1`, return `1 + minDepth(right)`; if `right == -1`, return `1 + minDepth(left)`.
- **Level-Order BFS (Early Exit):** Pops level-by-level incrementing `depth`. As soon as a node has `left == -1 && right == -1`, immediately returns `depth`!

### 4. Algorithm Blueprint
- **BFS Early Exit:**
  1. If `root == -1`, return `0`.
  2. Push `root`, initialize `depth = 1`.
  3. Pop `levelSize` nodes: if `left[u] == -1 && right[u] == -1`, return `depth`.
  4. Push non-`-1` children, then `depth++`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Postorder DFS (Single-Child Guard)** | $O(n)$ | $O(h)$ call stack | Return `1 + other` if one child is `-1` | Explores entire tree even when leaf is at depth 2 |
| **Level-Order BFS (Early Exit)** | **$O(n)$** *(often $O(2^{\text{minDepth}})$ early!)* | $O(w)$ queue | Return `depth` on **first leaf** dequeued | Terminates immediately at shallowest leaf |

---

## Step-by-Step Dry-Run Trace (`[2, null, 3, null, 4, null, 5, null, 6]`)

| Depth | Node | Leaf? (`L==-1 && R==-1`) | Action |
| :---: | :---: | :---: | :--- |
| `1` | `2` | No (`right = 3`) | Push `3`, `depth = 2` |
| `2` | `3` | No (`right = 4`) | Push `4`, `depth = 3` |
| `3` | `4` | No (`right = 5`) | Push `5`, `depth = 4` |
| `4` | `5` | No (`right = 6`) | Push `6`, `depth = 5` |
| `5` | `6` | **Yes** | **Return `5`** |

---

## Edge Cases & Common Pitfalls

1. **Single-child node returning `1`:** Blindly copying `maxDepth`'s `1 + min(L, R)` returns `1 + min(0, 4) = 1` on `[2, null, 3, ...]`, which is **WRONG** because `2` is not a leaf.
2. **Empty tree (`root == -1`):** Returns `0`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [09-minimum-depth-of-binary-tree.cpp](09-minimum-depth-of-binary-tree.cpp) — tests both `minDepthDFS` and `minDepthBFS`.
- **Pure Raw-Array C++ (Zero STL):** [09-minimum-depth-of-binary-tree-array.cpp](09-minimum-depth-of-binary-tree-array.cpp) — uses `RawTree` and circular `RawQueue`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ worst case; BFS stops early once the shallowest leaf is reached.
- **Space Complexity:** $O(h)$ stack for DFS; $O(w)$ queue for BFS.
