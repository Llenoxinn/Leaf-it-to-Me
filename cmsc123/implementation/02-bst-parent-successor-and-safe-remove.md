# Part 1 — 02. Parent-Pointer `successor`, `ancestor`, `descendant` & Segfault-Free `remove`

- **Exam Style:** Part 1 — Implementation (directly combines Lecture Quiz `successor`, **MP 11**, and the **Remove MP Destructor Segfault** slide!)
- **Twists & Constraints:**
  1. `node* successor(node *n)` and `node* predecessor(node *n)` using `parent` pointers in $O(h)$ time and $O(1)$ space.
  2. `bool ancestor(int a, int b)` and `bool descendant(int a, int b)` (proper ancestor/descendant — `ancestor(a, a)` MUST return `false`!).
  3. `bool remove(int x)` handling all 3 cases (leaf, 1 child, 2 children) **without** leaving dangling `left`/`right`/`parent` pointers so `~BST()` NEVER segfaults!

---

## How to Approach This on an Exam

### 1. `ancestor(a, b)` & `descendant(a, b)` (MP 11)
- If `a == b`, immediately return `false` (must be a **proper** ancestor!).
- Find node `a` starting from `root` using BST search; if `NULL`, return `false`.
- From node `a`, search downward for `b` using BST search! If found, `a` is a proper ancestor of `b`!
- `descendant(a, b)` is simply `ancestor(b, a)`.

### 2. `successor(node *n)` (Lecture Quiz)
- **Case A (`n->right != NULL`):** Return leftmost node in `n->right`.
- **Case B (`n->right == NULL`):** Climb `p = n->parent` while `p != NULL && n == p->right`. Return `p`.

### 3. Segfault-Free `remove(int x)` Checklist
Before calling `delete z`:
- If `z` has **2 children**: copy `succ->item` into `z->item`, then switch target `z = succ` (now guaranteed $\le 1$ child!).
- Let `child = (z->left != NULL) ? z->left : z->right`.
- **Step A:** If `child != NULL`, set `child->parent = z->parent`!
- **Step B:** If `z->parent == NULL`, set `root = child`; else if `z->parent->left == z`, set `z->parent->left = child`; else set `z->parent->right = child`!
- **Step C:** `delete z; size--;`

---

## Implementation
- **C++ Solution:** [02-bst-parent-successor-and-safe-remove.cpp](02-bst-parent-successor-and-safe-remove.cpp)
