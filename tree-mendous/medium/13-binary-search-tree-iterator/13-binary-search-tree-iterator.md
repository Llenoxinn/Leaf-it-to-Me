# 13. Binary Search Tree Iterator (LeetCode #173)

- **Difficulty:** Medium
- **Pattern:** Lazy Left-Spine Stack Iterator ($O(h)$ Memory, $O(1)$ Amortized `next()`)
- **Reference:** [LeetCode 173 — Binary Search Tree Iterator](https://leetcode.com/problems/binary-search-tree-iterator/)

---

## Problem Statement

Implement the `BSTIterator` class representing an iterator over the **in-order traversal** of a binary search tree (BST):
- `hasNext()`: returns `true` if there exists a next number in the traversal.
- `next()`: moves the cursor to the right and returns the next smallest number.
*(Follow-up goal: `next()` and `hasNext()` run in **average $O(1)$ time** and use **$O(h)$ memory**, where $h$ is tree height.)*

### Example

```text
        7
       / \
      3  15
        /  \
       9   20

Calls: next()->3, next()->7, hasNext()->true, next()->9, hasNext()->true,
       next()->15, hasNext()->true, next()->20, hasNext()->false
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Pausing and resuming an **inorder traversal on demand** requires turning recursive call frames into an explicit controlled **stack** holding only the current root-to-leftmost ancestor spine!

### 2. Brute Force Bottleneck
Eagerly flattening the whole tree into a vector during construction takes $O(n)$ memory even if the caller only pulls 2 elements, failing the $O(h)$ space follow-up. Pushing only the left spine lazily maintains at most $h$ indices in memory.

### 3. Data Structure Design
Inside `TreeArena`:
- **Approach 1 (Eager Flatten Iterator):** Runs inorder DFS once in constructor into `vals[]` ($O(n)$ space, $O(1)$ strict `next()`).
- **Approach 2 (Lazy Left-Spine Stack Iterator):** Helper `pushLeftSpine(t, u)` pushes `u, left[u], left[left[u]], ...`. `next(t)` pops `u`, pushes `pushLeftSpine(t, t.right[u])`, and returns `t.val[u]`.

### 4. Algorithm Blueprint (Lazy Stack Iterator)
1. **Init:** Call `pushLeftSpine(t, root)`.
2. **`hasNext()`:** Return `!st.empty()`.
3. **`next(t)`:** Pop `u = st.top()`, call `pushLeftSpine(t, t.right[u])`, return `t.val[u]`.
4. **Amortized Time Proof:** Over $n$ total calls to `next()`, each of the $n$ nodes is pushed onto `st` **exactly once** and popped **exactly once** $\implies O(1)$ amortized time per `next()`!

---

## BST Solution vs. Fastest Optimal Solution

| Approach | Init Time | `next()` Time | Space | Key Mechanism |
| :--- | :---: | :---: | :---: | :--- |
| **Eager Inorder Flatten Iterator** | $O(n)$ | $O(1)$ worst | $O(n)$ vector | Pre-compute full inorder array at construction |
| **Lazy Left-Spine Stack Iterator** | **$O(h)$** | **$O(1)$ amortized** | **$O(h)$** stack | Push left spine on demand; each node pushed & popped once |

---

## Step-by-Step Dry-Run Trace (`[7, 3, 15, null, null, 9, 20]`)

| Operation | Stack Before (bottom -> top) | Action | Returned | Stack After |
| :--- | :--- | :--- | :---: | :--- |
| `init(7)` | `[]` | Push left spine `7 -> 3` | — | `[7, 3]` |
| `next()` | `[7, 3]` | Pop `3`, `right[3] = -1` | **`3`** | `[7]` |
| `next()` | `[7]` | Pop `7`, push left spine of `15` (`15 -> 9`) | **`7`** | `[15, 9]` |
| `next()` | `[15, 9]` | Pop `9`, `right[9] = -1` | **`9`** | `[15]` |
| `next()` | `[15]` | Pop `15`, push left spine of `20` (`20`) | **`15`** | `[20]` |
| `next()` | `[20]` | Pop `20`, `right[20] = -1` | **`20`** | `[]` (`hasNext() == false`) |

---

## Edge Cases & Common Pitfalls

1. **Empty tree (`root == -1`):** `hasNext()` immediately returns `false`.
2. **Right child with a deep left subtree:** `next()` MUST call `pushLeftSpine(t, t.right[u])`, not just push `t.right[u]`!

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [13-binary-search-tree-iterator.cpp](13-binary-search-tree-iterator.cpp) — tests both `EagerBSTIterator` and `LazyBSTIterator` across normal, empty, and right-heavy trees.
- **Pure Raw-Array C++ (Zero STL):** [13-binary-search-tree-iterator-array.cpp](13-binary-search-tree-iterator-array.cpp) — runs both iterators using `RawTree` and fixed-size raw arrays.

---

## Time & Space Complexity

- **Time Complexity:** `hasNext()` is $O(1)$; `next()` is $O(1)$ amortized (every node enters/leaves the stack once across a full iteration).
- **Space Complexity:** **$O(h)$** for Lazy Left-Spine Stack ($O(n)$ for Eager Flatten).
