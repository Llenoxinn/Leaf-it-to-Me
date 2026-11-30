# 06. Same Tree (LeetCode #100)

- **Difficulty:** Easy
- **Pattern:** Simultaneous Structural & Value DFS
- **Reference:** [LeetCode 100 — Same Tree](https://leetcode.com/problems/same-tree/)

---

## Problem Statement

Given the roots of two binary trees `p` and `q`, return `true` if they are **structurally identical** and every corresponding pair of nodes has the **same value**, and `false` otherwise.

### Examples
```text
p:   1          q:   1           -> true
    / \             / \
   2   3           2   3

p:   1          q:   1           -> false (left vs right child differs!)
    /                 \
   2                   2
```

---

## How to Approach This Problem

Walk both trees in lockstep:
1. If `p == NULL && q == NULL` $\rightarrow$ both ended together: `return true`.
2. If `p == NULL || q == NULL` $\rightarrow$ only one ended (shape mismatch!): `return false`.
3. If `p->val != q->val` $\rightarrow$ value mismatch: `return false`.
4. Return `isSameTree(p->left, q->left) && isSameTree(p->right, q->right)`.

---

## Complexity
- **Time:** $O(\min(n, m))$ — stops at the first mismatch.
- **Space:** $O(\min(h_1, h_2))$ recursion stack.

---

## Implementation
- **C++ Solution:** [06-same-tree.cpp](06-same-tree.cpp)
