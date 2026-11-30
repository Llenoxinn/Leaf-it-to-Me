# AVLanche (AVL Tree & Splay Tree)

Self-balancing Binary Search Trees from CMSC 123: **AVL Trees** (strict height balance via 4 rotations) and **Splay Trees** (self-adjusting access-to-root rotations with `split` and `join`).

---

## 1. AVL Tree (Adelson-Velskii & Landis)

### Balance Invariant
For every node $n$:
$$|\text{height}(n.\text{left}) - \text{height}(n.\text{right})| \le 1$$
with $\text{height}(\text{NULL}) = -1$ and $\text{height}(\text{leaf}) = 0$.
- Guaranteed tree height: $h < 1.44 \log_2(n + 2) = O(\log n)$.
- **Worst-case time complexity:** $O(\log n)$ for `search`, `minimum`, `maximum`, `insert`, and `remove`.

### The 4 Rotations

| Imbalance Case | Subtree Pattern | Rotation |
| :--- | :--- | :--- |
| **LL (Left-Leaning)** | `lh - rh == 2` and left child has `lh >= rh` | `rightRotate(n)` |
| **RR (Right-Leaning)** | `rh - lh == 2` and right child has `rh >= lh` | `leftRotate(n)` |
| **LR (Left-Right)** | `lh - rh == 2` and left child has `rh > lh` | `leftRotate(n->left)` then `rightRotate(n)` |
| **RL (Right-Left)** | `rh - lh == 2` and right child has `lh > rh` | `rightRotate(n->right)` then `leftRotate(n)` |

### Lecture Verification Sequence
Inserting **`10, 20, 30, 40, 50, 60, 70, 80, 71, 61, 51, 41, 31, 21, 11`**:
- Triggers RR rotations at `30`, `50`, `60`, `70`
- Triggers RL double rotations at `71`, `61`, `51`
- Final root after all 15 inserts: **`60`** (`left = 40`, `right = 70`)
- Deleting **`80`**: triggers LL right rotation at `60` $\rightarrow$ new root becomes **`40`** (`left = 20`, `right = 60`)!

---

## 2. Splay Tree (Self-Adjusting BST)

Moves every accessed node to the root using 3 rotation patterns:
- **Zig:** Parent is root $\rightarrow$ single rotation.
- **Zig-Zig:** Node and parent are both left (or both right) children $\rightarrow$ rotate **grandparent first**, then parent.
- **Zig-Zag:** Opposite sides $\rightarrow$ rotate **parent first**, then grandparent.

Supports `access(x)`, `join(t1, t2)`, `split(x)`, `insert(x)` (via `split`), and `remove(x)` (via `access` + `join`) in **$O(\log n)$ amortized** time with **zero** height/balance metadata.

---

## Build & Run

```powershell
# Lecture / MP 12 style (completes prof's avl.cpp stubs)
g++ -std=c++17 -Wall -Wextra avlanche/avl.cpp -o avl.exe
.\avl.exe

# Alternative full AVL (adds delete + automated balance verifier)
g++ -std=c++17 -Wall -Wextra avlanche/avl-with-delete-alt.cpp -o avl_alt.exe
.\avl_alt.exe

# Splay Tree (zig, zig-zig, zig-zag, split, join, insert, remove)
g++ -std=c++17 -Wall -Wextra avlanche/splay.cpp -o splay.exe
.\splay.exe
```

- **Lecture / MP 12 Style AVL:** [`avl.cpp`](avl.cpp)
- **Alternative Full AVL (with `remove`):** [`avl-with-delete-alt.cpp`](avl-with-delete-alt.cpp)
- **Splay Tree Implementation:** [`splay.cpp`](splay.cpp)
- **Related Coursework MP:** [**MP 12 — Self-Balancing AVL Tree**](https://github.com/Llenoxinn/Data-Structures-Machine-Problems/tree/main/MP%2012)
- **Full Traces & Diagrams:** [`../treeNotes.md`](../treeNotes.md)
