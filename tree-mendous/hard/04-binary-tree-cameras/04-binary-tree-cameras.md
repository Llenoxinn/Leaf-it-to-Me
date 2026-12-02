# 04. Binary Tree Cameras (LeetCode #968)

- **Difficulty:** Hard
- **Pattern:** Greedy Bottom-Up 3-State Postorder / 3-State Tree DP
- **Reference:** [LeetCode 968 — Binary Tree Cameras](https://leetcode.com/problems/binary-tree-cameras/)

---

## Problem Statement

Given the `root` of a binary tree, we install cameras on tree nodes where each camera at a node monitors its **parent**, **itself**, and its **immediate children**. Return the **minimum number of cameras** needed to monitor all nodes of the tree.

### Examples

```text
Example 1:
        o
       /
      [CAM]
      /   \
     o     o
Output: 1   (camera on left child covers root, itself, and both leaves)

Example 2:
          o
         /
       [CAM]
       /
      o
     /
   [CAM]
     \
      o
Output: 2
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Minimum dominating set on a tree where each node interacts only with its immediate parent and children calls for **Bottom-Up Postorder Tree DP** or a **Greedy 3-State Postorder**.

### 2. Brute Force Bottleneck
Testing all $2^n$ subsets of camera placements takes exponential time. Bottom-up DP or greedy leaf-parent placement settles each subtree optimally in a single $O(n)$ pass.

### 3. Data Structure Design
Inside `TreeArena`:
- **3-State Tree DP:** Each node returns 3 optimal costs `{ coveredByParent, coveredNoParent, hasCamera }`:
  - `hasCamera`: `u` installs a camera (`1 + min3(L) + min3(R)`).
  - `coveredByParent`: `u` relies on its parent, so children must already be covered (`min(L.noCam, L.cam) + min(R.noCam, R.cam)`).
  - `coveredNoParent`: at least one child has a camera (`min(L.cam + min(R.noCam, R.cam), R.cam + min(L.noCam, L.cam))`).
- **Greedy 3-State Postorder:** Placing a camera on a leaf wastes the upward link (covers 0 parents vs. leaf's parent covering leaf, sibling, and grandparent). Pushing cameras as high as possible greedily uses **3 states**:
  - `0` = `NEEDS_COVER`
  - `1` = `HAS_CAMERA`
  - `2` = `COVERED` (including `-1` null sentinel!).

### 4. Algorithm Blueprint (Greedy Postorder)
1. Null node (`u == -1`) returns `2` (`COVERED`).
2. Recurse `L = dfs(left[u])`, `R = dfs(right[u])`.
3. If `L == 0 || R == 0`, install camera at `u` (`cameras++`, return `1`).
4. Else if `L == 1 || R == 1`, return `2` (`u` is covered by a child camera).
5. Else (`L == 2 && R == 2`) return `0` (`u` defers to its parent!).
6. At the root, if `dfs(root) == 0`, add 1 extra camera for the root.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **3-State Tree DP** | $O(n)$ | $O(h)$ stack | Maintain `{covByParent, covNoParent, hasCam}` costs | Works even on weighted camera-cost variants without greedy assumptions |
| **Greedy 3-State Postorder** | **$O(n)$** | **$O(h)$** stack | Single `int` state (`0/1/2`); defer to parent | Lowest constant factor and memory; minimal code |

---

## Step-by-Step Dry-Run Trace (`0 -> 0 -> (0, 0)` in Greedy Postorder)

| Node | `L` | `R` | Action | `cameras` | Returned State |
| :--- | :---: | :---: | :--- | :---: | :---: |
| Leaves (`0`, `0`) | `2` | `2` | Defer to parent | `0` | `0` (`NEEDS_COVER`) |
| Middle (`0`) | `0` | `0` | Child needs cover $\rightarrow$ **place camera!** | **`1`** | `1` (`HAS_CAMERA`) |
| Root (`0`) | `1` | `2` | Child has camera $\rightarrow$ covered | `1` | `2` (`COVERED`) |

---

## Edge Cases & Common Pitfalls

1. **Single-node tree:** Root gets `L = 2, R = 2`, returns `0`; the final `if (dfs(root) == 0) cameras++;` guard ensures it returns `1`, not `0`!
2. **Empty tree (`root == -1`):** Returns `2`, so `cameras` stays `0`.
3. **DP integer overflow:** Use `100000000` (not `INT_MAX`) as impossible-state `INF` so `INF + INF` never overflows `int`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [04-binary-tree-cameras.cpp](04-binary-tree-cameras.cpp) — tests both `minCameraCoverDP` and `minCameraCoverGreedy`.
- **Pure Raw-Array C++ (Zero STL):** [04-binary-tree-cameras-array.cpp](04-binary-tree-cameras-array.cpp) — runs both solutions on `RawTree`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ — single postorder traversal.
- **Space Complexity:** $O(h)$ recursion stack.
