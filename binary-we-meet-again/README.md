# Binary We Meet Again (Binary Tree)

Foundations of the **Binary Tree** data structure: search preliminaries, recursive tree definitions, node terminology, pointer layout (`item`, `left`, `right`, `parent`), level-order insertion, and recursive subtree metrics (`count`, `countLeaves`, `height`).

---

## Key Concepts

- **Why Trees?**
  - Searching an **arbitrary list** takes $O(n)$.
  - Searching a **sorted array** takes $O(\log n)$, but sorting costs $O(n \log n)$ and dynamic inserts/deletes require $O(n)$ shifting.
  - Searching **stacks** or **queues** takes $O(n)$ and is destructive unless restored.
  - Trees organize data hierarchically so ordered variants (BST, AVL, Splay) support fast search **and** dynamic updates.
- **Recursive Definition:** A binary tree is either empty (`NULL`) or consists of a `root` node with at most two disjoint binary subtrees, `left` ($T_L$) and `right` ($T_R$).
- **Terminology:**
  - **Root:** Top node with `parent == NULL`.
  - **Internal Node:** Has at least one non-NULL child.
  - **Leaf:** `left == NULL && right == NULL`.
  - **Depth:** Number of edges from root to node (`depth(root) = 0`).
  - **Height:** Number of edges on the longest path from node to a leaf (`height(leaf) = 0`, `height(NULL) = -1`).

---

## Node Structure (`binTree.cpp`)

```cpp
class Node {
public:
    int item;
    Node *left, *right, *parent;
    Node(int x) {
        item = x;
        left = right = parent = NULL;
    }
};
```

### Level-Order Insertion Trace (`0, 1, 2, 3, 4`)
Using a queue, `insert(&root, x)` locates the first open child slot level-by-level:
```text
        0
      /   \
     1     2
    / \
   3   4
```
- `count(root)` = `5`
- `countLeaves(root)` = `3` (`3, 4, 2`)
- `height(root)` = `2`

---

## Build & Run

```powershell
g++ -std=c++17 -Wall -Wextra binary-we-meet-again/binTree.cpp -o binTree.exe
.\binTree.exe
```

- **Code:** [`binTree.cpp`](binTree.cpp)
- **Full Notes:** [`../treeNotes.md`](../treeNotes.md)
