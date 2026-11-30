# Part 1 — 03. Augmented BST with `subtreeSize` ($O(h)$ `kthSmallest` & `rank`)

- **Exam Style:** Part 1 — Implementation (modeled on CMSC 123 Exam 1D: *"keep an extra structural invariant (`mid` / `subtreeSize`) updated after every insert/remove"*!)
- **Twists & Constraints:**
  1. Every node stores `int subtreeSize` = total nodes in the subtree rooted at that node (including itself).
  2. `insert(int x)` and `remove(int x)` must keep `subtreeSize` exact at **every ancestor** in $O(h)$ time.
  3. `int kthSmallest(int k)` (1-indexed) and `int rank(int x)` (# of keys strictly less than `x`) must run in **$O(h)$ time** and **$O(1)$ extra space** (NO inorder traversal!).

---

## How to Approach This on an Exam

### Maintaining `subtreeSize`
- On `insert(x)`: if `x` is NOT a duplicate, attach the new leaf with `subtreeSize = 1`, then walk up `curr = n->parent` incrementing `curr->subtreeSize++` all the way to `root`.
- On `remove(x)`: after splicing out `z` (leaf or 1-child after Case 3 reduction), walk up `curr = splicedParent` decrementing `curr->subtreeSize--` all the way to `root`.

### $O(h)$ `kthSmallest(int k)`
At `curr`, let `leftCount = (curr->left ? curr->left->subtreeSize : 0)`:
- If `k == leftCount + 1`: **`curr->item` is the `k`-th smallest!**
- If `k <= leftCount`: go left (`curr = curr->left`).
- Else: subtract `k -= (leftCount + 1)` and go right (`curr = curr->right`)!

### $O(h)$ `rank(int x)` (Count of keys `< x`)
Walk `curr = root`, `int countLess = 0`:
- If `x <= curr->item`: go left.
- If `x > curr->item`: **everything in `curr->left` AND `curr` itself** is strictly less than `x` $\rightarrow$ `countLess += leftCount + 1; curr = curr->right;`.

---

## Implementation
- **C++ Solution:** [03-bst-augmented-subtree-size-kth.cpp](03-bst-augmented-subtree-size-kth.cpp)
