# BST Friends Forever (Binary Search Tree)

Complete study guide and C++ implementation for the **Binary Search Tree (BST)**: search, minimum, maximum, inorder successor/predecessor, insertion, all 3 deletion cases, height, and why buggy `remove()` implementations crash destructors.

---

## 1. The BST Property
For every node `n`:
- All keys in `n->left` are `< n->item`
- All keys in `n->right` are `> n->item` (or `>=` if duplicates are allowed)
- **Inorder traversal** visits keys in **sorted ascending order**.

---

## 2. Core Operations & Traces

### `remove(x)` — The 3 Cases
1. **Leaf (0 children):** Unlink from parent (or set `root = NULL`), then `delete target`.
2. **One Child:** Bypass `target` so `target->parent` points directly to `child`, **and** update `child->parent = target->parent` (or `root = child`), then `delete target`.
3. **Two Children:** Locate the **inorder successor** `succ = minimum(target->right)`. Copy `target->item = succ->item`. Splice out `succ` (which has **at most a right child**) using Case 1 or Case 2, then `delete succ`.

### `successor(Node *n)` (Lecture Quiz)
- If `n->right != NULL`: return `minimum(n->right)`.
- Else: walk up `p = n->parent` while `p != NULL && n == p->right`. Return `p` (first ancestor reached via a left link, or `NULL` if `n` is the tree maximum).

### Why `~BST()` Segfaults When `remove()` Has a Bug
- Forgetting to set `parent->left = NULL` / `parent->right = NULL` before `delete target` leaves a **dangling pointer**.
- Normal lookups may skip the freed branch, but when `~BST()` traverses every node recursively, it dereferences freed memory and triggers a **segmentation fault (double-free / use-after-free)**.
- Always unlink from `parent` (or update `root`) AND update `child->parent` before deleting!

---

## 3. Complexity

| Operation | Balanced BST ($h = O(\log n)$) | Worst Case (Skewed / Sorted Inserts, $h = n - 1$) |
| :--- | :---: | :---: |
| `search`, `minimum`, `maximum` | $O(\log n)$ | $O(n)$ |
| `insert`, `remove`, `successor` | $O(\log n)$ | $O(n)$ |
| `height`, `count`, traversals | $O(n)$ | $O(n)$ |

---

## Build & Run

```powershell
g++ -std=c++17 -Wall -Wextra bst-friends-forever/bst.cpp -o bst.exe
.\bst.exe
```

- **Code:** [`bst.cpp`](bst.cpp)
- **Full Notes:** [`../treeNotes.md`](../treeNotes.md)
