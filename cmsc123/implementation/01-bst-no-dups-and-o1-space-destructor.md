# Part 1 — 01. No-Duplicates BST Insert + O(1)-Space Direct Destructor

- **Exam Style:** Part 1 — Implementation (modeled directly on CMSC 123 Exam 1A & 1B!)
- **Twists & Constraints:**
  1. **`bool BST::insert(int x)`**: Inserts `x` into a parent-linked BST, maintains `int size`, and **rejects duplicates** (`return false`). **NOT allowed to call `search(x)`** — must detect duplicates and insert in a **single downward pass** with $O(1)$ extra space and ZERO memory leaks!
  2. **`BST::~BST()`**: Must free every node in the tree in **$O(n)$ time** and **$O(1)$ extra space**! **NOT allowed to call `remove()`**, **NOT allowed to use recursion** (which costs $O(h)$ stack space!), and **NOT allowed to allocate a stack/queue**!

---

## How to Approach This on an Exam

### Twist 1: Single-Pass No-Duplicates Insert
Walk `curr = root` with `prev = NULL`:
- If `x == curr->item`: immediately `return false;` **before** allocating `new Node(x)` (avoids memory leaks!).
- Otherwise step left (`x < curr->item`) or right (`x > curr->item`).
- When `curr == NULL`, allocate `Node *n = new Node(x); n->parent = prev;` and link onto `prev->left` or `prev->right` (or `root = n` if `prev == NULL`), increment `size++`, and `return true;`.

### Twist 2: Iterative $O(1)$-Extra-Space Destructor via `parent` Pointers!
How do you delete a tree with NO recursion and NO stack? **Walk postorder using `parent` pointers and detach each child pointer as you go!**
1. Start at `Node *curr = root;`
2. While `curr != NULL`:
   - If `curr->left != NULL`: move down `curr = curr->left;`
   - Else if `curr->right != NULL`: move down `curr = curr->right;`
   - Else (`curr` is a **leaf**!):
     - Save `Node *p = curr->parent;`
     - Unlink `curr` from `p` (`if (p != NULL) { if (p->left == curr) p->left = NULL; else p->right = NULL; }`)
     - `delete curr;`
     - Move back up: `curr = p;`
3. Finally set `root = NULL; size = 0;`.

> **Why is this $O(n)$ time and $O(1)$ space?** Every edge is traversed at most twice (once going down, once returning to `p` after deleting the leaf), and we only ever store 2 local pointers (`curr`, `p`)!

---

## Common Exam Traps That Lose Points
1. Allocating `new Node(x)` before checking `x == curr->item` $\rightarrow$ memory leak on duplicates!
2. Using recursive `destroy(root)` when the prompt explicitly says **$O(1)$ space** $\rightarrow$ recursion uses $O(h) = O(n)$ call-stack space!
3. Forgetting to set `p->left = NULL` / `p->right = NULL` before stepping back to `p` $\rightarrow$ infinite loop / use-after-free segfault!

---

## Implementation
- **C++ Solution:** [01-bst-no-dups-and-o1-space-destructor.cpp](01-bst-no-dups-and-o1-space-destructor.cpp)
