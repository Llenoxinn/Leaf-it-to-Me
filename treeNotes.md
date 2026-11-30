# Tree ADT — Complete Lecture & Study Notes

Comprehensive study notes on the **Tree ADT** in **C++** (CMSC 123), covering search preliminaries, general & binary tree terminology, all four traversals (with Euler-tour visual traces), expression trees, Binary Search Trees (including 3-case removal, successor, and destructor segfault pitfalls), AVL self-balancing trees (all 4 rotations + full 15-insert & delete traces), and Splay Trees (`zig`, `zig-zig`, `zig-zag`, `join`, `split`, `insert`, `remove`).

---

## 1. Preliminaries: Why Do We Need Trees?

**Search** is one of the central problems in computing — powering search engines, bank account lookups, library catalogs, e-commerce inventories, streaming catalogs, and music apps.

### Searching in Linear Structures

| Data Structure | Search Time | Dynamic Insert / Delete | Bottleneck |
| :--- | :---: | :---: | :--- |
| **Unsorted List / Array** | $O(n)$ (linear) | $O(1)$ append / $O(n)$ delete | Must scan potentially every element |
| **Sorted Array (Binary Search)** | $O(\log n)$ (logarithmic) | $O(n)$ shifting; initial sort is $O(n \log n)$ | Maintaining sorted order on every update is expensive |
| **Queue (FIFO)** | $O(n)$ (destructive unless restored) | $O(1)$ enqueue/dequeue | Only front/rear accessible |
| **Stack (LIFO)** | $O(n)$ (destructive unless restored) | $O(1)$ push/pop | Only top accessible |
| **Balanced Search Tree (AVL)** | **$O(\log n)$** | **$O(\log n)$** | Fast search **without** re-sorting the entire collection! |

> **Core Motivation:** A tree ADT lets us achieve fast $O(\log n)$ search **while** supporting dynamic insertions and deletions without paying the prohibitive $O(n \log n)$ cost of re-sorting a list.

---

## 2. General Tree Definition & Terminology

A **Tree** is a collection of nodes:
- It may be **empty** (`root == NULL`).
- Otherwise, it consists of a distinguished node $r$, called the **root**, and zero or more non-empty disjoint **(sub)trees** $T_1, T_2, T_3, \dots, T_k$, each of whose roots is connected by a directed edge from $r$.
- The root of each subtree $T_i$ is a **child** of $r$, and $r$ is the **parent** of each subtree root.

### Visual General Tree Example (`A` through `Q`)

```mermaid
graph TD
    A["A (ROOT)"] --> B["B (LEAF)"]
    A --> C["C (LEAF)"]
    A --> D["D (INTERNAL)"]
    A --> E["E (INTERNAL)"]
    A --> F["F (INTERNAL)"]
    A --> G["G (INTERNAL)"]
    D --> H["H (LEAF)"]
    E --> I["I (LEAF)"]
    E --> J["J (INTERNAL)"]
    J --> P["P (LEAF)"]
    J --> Q["Q (LEAF)"]
    F --> L["L (LEAF)"]
    F --> M["M (LEAF)"]
    F --> N["N (LEAF)"]
    G --> O["O (LEAF)"]
```

### Essential Terminology

| Term | Definition | Example in Tree Above |
| :--- | :--- | :--- |
| **Root** | The single top-most node (has no parent) | `A` |
| **Leaf (External Node)** | A node with **zero** children | `B, C, H, I, P, Q, L, M, N, O` |
| **Internal Node** | A node with **at least one** child | `A, D, E, F, G, J` |
| **Parent / Child** | Direct upper / lower neighbor connected by an edge | `E` is parent of `I, J`; `P, Q` are children of `J` |
| **Siblings** | Nodes sharing the same parent | `L, M, N` are siblings |
| **Path & Length** | Sequence of edges from ancestor to descendant; length = number of **edges** | `A -> E -> J -> P` has length `3` |
| **Depth of node $v$** | Number of edges on the path from the **root** down to $v$ (root has depth `0`) | `depth(A) = 0`, `depth(J) = 2`, `depth(P) = 3` |
| **Height of node $v$** | Number of edges on the **longest** path from $v$ down to a leaf (`height(leaf) = 0`, `height(NULL) = -1`) | `height(J) = 1`, `height(E) = 2`, `height(A) = 3` |
| **Height of Tree** | Height of its root (`-1` if empty, `0` if single node) | `3` |

---

## 3. Binary Tree

A **Binary Tree** is a tree in which **no node can have more than two children** — a left subtree $T_L$ and a right subtree $T_R$ (either or both may be empty).

### Standard Lecture Binary Tree (`A..Q`)

```text
            A
          /   \
         D     E
        / \   / \
       H   I J   L
          /   \
         P     Q
```

### Templated `node` Class (Lecture Convention)

```cpp
template <class T>
class node {
public:
    T item;
    node *left;
    node *right;
    node *prnt; // also named `parent` in binTree.cpp / bst.cpp / avl.cpp

    node() {
        item = 0;
        left = right = prnt = NULL;
    }

    node(T x) {
        item = x;
        left = right = prnt = NULL;
    }
};
```

### Level-Order Insertion (Complete Binary Tree Fill)
In a general binary tree without ordering rules (`binTree.cpp`), `insert(node **r, int x)` uses a `queue<node*>` to find the **first node in BFS order** that has a `NULL` left or right child, attaches the new node there, and links `n->parent = d`.
- Inserting `0, 1, 2, 3, 4` produces:
```text
        0
      /   \
     1     2
    / \
   3   4
```

### Lecture Quiz: Count Nodes in a (Sub)tree Rooted at `n`
> **Prompt:** Given `node *n` (root of the tree or any subtree), return the total number of nodes present in the tree rooted at `n`.

```cpp
int count(node *n) {
    if (n == NULL)
        return 0;
    else
        return 1 + count(n->left) + count(n->right);
}
```
- **Time:** $O(N)$ — visits every node in the subtree exactly once.
- **Space:** $O(h)$ — recursion stack depth equals tree height $h$.

---

## 4. Tree Traversals (Euler-Tour Visual Method)

Imagine walking a continuous path **around the outside perimeter** of the binary tree, starting to the left of the root and hugging every edge counterclockwise until returning to the top of the root. You pass each node **3 times**:

1. **Left side (1st visit)** $\rightarrow$ **Preorder** (`Root -> Left -> Right`)
2. **Bottom / Underneath (2nd visit)** $\rightarrow$ **Inorder** (`Left -> Root -> Right`)
3. **Right side (3rd visit)** $\rightarrow$ **Postorder** (`Left -> Right -> Root`)

### Complete Trace on the Lecture Binary Tree

```text
            A
          /   \
         D     E
        / \   / \
       H   I J   L
          /   \
         P     Q
```

| Traversal | Order Rule | Visit Sequence on Tree Above | Implementation Mechanism |
| :--- | :--- | :--- | :--- |
| **Preorder** | `Root, Left, Right` | **`A D H I P E J Q L`** | Recursion / Explicit Stack |
| **Inorder** | `Left, Root, Right` | **`H D P I A J Q E L`** | Recursion / Explicit Stack |
| **Postorder** | `Left, Right, Root` | **`H P I D Q J L E A`** | Recursion / Explicit Stack |
| **Level Order** | Top-to-bottom, left-to-right | **`A D E H I J L P Q`** | Queue (BFS) |

### Code Templates

```cpp
void preOrder(node *r) {
    if (r != NULL) {
        cout << r->item << " ";
        preOrder(r->left);
        preOrder(r->right);
    }
}

void inOrder(node *r) {
    if (r != NULL) {
        inOrder(r->left);
        cout << r->item << " ";
        inOrder(r->right);
    }
}

void postOrder(node *r) {
    if (r != NULL) {
        postOrder(r->left);
        postOrder(r->right);
        cout << r->item << " ";
    }
}

void levelOrder(node *r) {
    if (r != NULL) {
        queue<node*> q;
        q.push(r);
        while (!q.empty()) {
            node *d = q.front();
            q.pop();
            cout << d->item << " ";
            if (d->left != NULL)  q.push(d->left);
            if (d->right != NULL) q.push(d->right);
        }
        cout << endl;
    }
}
```

> **Complexity of ALL 4 Traversals:** Time is $O(n)$ (every node visited once). Auxiliary space is $O(h)$ for recursive DFS traversals and $O(w) \le O(n)$ for level-order BFS (where $w$ is the maximum width of the tree).

---

## 5. Application: Expression Trees

An **Expression Tree** represents an arithmetic expression as a binary tree:
- **Leaves** = **operands** (`a, b, c, ...` or numbers)
- **Internal nodes** = **operators** (`+, -, *, /`)

### Building the Tree for `(a + b * c) + ((d * e + f) * g)`

**Rule:** Find the **lowest-precedence operator outside all parentheses** — that becomes the root! Recursively build the left sub-expression as `left` and the right sub-expression as `right`.

1. Top-level split: `(a+b*c)` **`+`** `((d*e+f)*g)` $\rightarrow$ root is `+`.
2. Left sub-expression `a + b * c`: `+` has lower precedence than `*` $\rightarrow$ `+` with left `a`, right `(b * c)`.
3. Right sub-expression `(d * e + f) * g`: `*` is outside inner parens $\rightarrow$ `*` with left `(d * e + f)`, right `g`.
4. Sub-expression `d * e + f`: `+` has lower precedence than `*` $\rightarrow$ `+` with left `(d * e)`, right `f`.

```mermaid
graph TD
    R["+"] --> L1["+"]
    R --> R1["*"]
    L1 --> A["a"]
    L1 --> M1["*"]
    M1 --> B["b"]
    M1 --> C["c"]
    R1 --> P2["+"]
    R1 --> G["g"]
    P2 --> M2["*"]
    P2 --> F["f"]
    M2 --> D["d"]
    M2 --> E["e"]
```

### Converting to Prefix / Infix / Postfix via Traversals

| Traversal | Notation Produced | Output for `(a+b*c)+((d*e+f)*g)` |
| :--- | :--- | :--- |
| **Preorder** (`Root, L, R`) | **Prefix** (Polish Notation) | `+ + a * b c * + * d e f g` |
| **Inorder** (`L, Root, R`) | **Infix** (needs parens around internal subtrees!) | `((a + (b * c)) + (((d * e) + f) * g))` |
| **Postorder** (`L, R, Root`) | **Postfix** (Reverse Polish Notation) | **`a b c * + d e * f + g * +`** |

### Postorder Evaluation Trace
To **evaluate** an expression tree, run **postorder**:
1. If `n` is a leaf, return its numeric value.
2. Recursively compute `leftVal = eval(n->left)` and `rightVal = eval(n->right)`.
3. Apply operator `n->item` to `(leftVal, rightVal)` and return!
- Equivalently, you can evaluate the postfix output `a b c * + d e * f + g * +` with a **Stack**: push operands; on an operator, pop `rhs`, pop `lhs`, compute `lhs op rhs`, push result.

---

## 6. Binary Search Tree (BST)

### The BST Invariant
For **every** node `n` in the tree:
- Every key in the **entire left subtree** rooted at `n->left` is **strictly less** than `n->item`.
- Every key in the **entire right subtree** rooted at `n->right` is **greater** than (or $\ge$, depending on duplicate policy) `n->item`.

> **Key Consequence:** An **Inorder traversal** of any valid BST visits its keys in **sorted ascending order**!

### Lecture Reference BST

```text
                      50
                   /      \
                 41        80
                /  \      /  \
              15    44   57   99
                \     \      /
                26    46    88
               /  \        /  \
             19    39     82   93
                  /         \
                 27          85
```

### Operation Traces on the Reference BST

#### 1. `search(52)` — Unsuccessful Search
| Step | Current Node | Comparison (`52` vs `curr->item`) | Direction |
| :---: | :---: | :--- | :--- |
| 1 | `50` | `52 > 50` | Go `right` |
| 2 | `80` | `52 < 80` | Go `left` |
| 3 | `57` | `52 < 57` | Go `left` -> `NULL`! |
- **Result:** `52` not found. **Comparison count = `3`** (only 3 nodes inspected out of 15!).

#### 2. `search(85)` — Successful Search
- Path: `50` (`>`) $\rightarrow$ `80` (`>`) $\rightarrow$ `99` (`<`) $\rightarrow$ `88` (`<`) $\rightarrow$ `82` (`>`) $\rightarrow$ **`85`** (found!).
- **Comparison count = `6`** (equals `depth(85) + 1`).

#### 3. `minimum(r)` & `maximum(r)`
- **`minimum`:** Follow `left` pointers until `r->left == NULL` $\rightarrow$ `50 -> 41 -> 15` (**`15`**).
- **`maximum`:** Follow `right` pointers until `r->right == NULL` $\rightarrow$ `50 -> 80 -> 99` (**`99`**).

#### 4. `insert(40)`
- Descend like `search(40)`: `50` (`<`) $\rightarrow$ `41` (`<`) $\rightarrow$ `15` (`>`) $\rightarrow$ `26` (`>`) $\rightarrow$ `39` (`>`) $\rightarrow$ `NULL`.
- Attach `40` as `39->right` and set `40->parent = 39`.

#### 5. Building a BST Step-by-Step: `50, 25, 36, 10, 80, 91, 84, 29`
```text
          50
        /    \
      25      80
     /  \       \
   10    36      91
        /       /
      29      84
```

#### 6. `remove(x)` — The 3 Mandatory Cases

| Case | Description | Pointer Action | Lecture Example |
| :--- | :--- | :--- | :--- |
| **Case 1: Leaf (0 children)** | `target->left == NULL && target->right == NULL` | Unlink from parent (or set `root = NULL` if root), then `delete target`. | `remove(84)`: unlink `91->left = NULL`, `delete 84`. |
| **Case 2: One Child** | Exactly one of `left` or `right` is non-NULL | Bypass `target`: connect `target->parent` directly to `target`'s single child `child`, **AND** update `child->parent = target->parent` (or `root = child`), then `delete target`. | `remove(80)`: `50->right = 91`, `91->parent = 50`, `delete 80`. |
| **Case 3: Two Children** | Both `left` and `right` are non-NULL | Find **Inorder Successor** `succ = minimum(target->right)` (or Inorder Predecessor `maximum(target->left)`). Copy `target->item = succ->item`. Now delete `succ` — guaranteed to have **at most 1 child** (right child only), so it reduces cleanly to Case 1 or Case 2! | `remove(50)`: `minimum(right subtree at 80)` is `55` (via `80 -> 60 -> 55`). Copy `55` into root, unlink & delete leaf `55` (`60->left = NULL`). |

### Lecture Quiz: `bstnode* successor(bstnode *n)`
Given a pointer `n` inside a BST with `parent` pointers, find the node with the **smallest key strictly greater than `n->item`**:
1. **Case A (`n->right != NULL`):** The successor is the **leftmost node** in `n`'s right subtree (`minimum(n->right)`).
2. **Case B (`n->right == NULL`):** Climb up via `parent` pointers as long as `n` is a **right child** of its parent (`while (p != NULL && n == p->right)`). The first ancestor where we step up from the **left** is the successor (or `NULL` if `n` is the tree's maximum!).

```cpp
bstnode* successor(bstnode *n) {
    if (n == NULL) return NULL;
    if (n->right != NULL) {
        bstnode *curr = n->right;
        while (curr->left != NULL) curr = curr->left;
        return curr;
    }
    bstnode *p = n->parent;
    while (p != NULL && n == p->right) {
        n = p;
        p = p->parent;
    }
    return p;
}
```

### ⚠️ Notes on the Remove MP: Why Destructors Suddenly Segfault!
A classic CMSC 123 debugging lesson from the slides:
> *"The `remove` operation worked for all test cases... then when the destructor `~BST()` was implemented, segmentation faults suddenly appeared! Why?"*

**Root Cause:** `remove` was **not** properly unlinking pointers before calling `delete`!
- **Dangling child pointer:** You did `delete target;` without setting `target->parent->left = NULL` (or `right = NULL`). Traversals might happen to miss it, or it only breaks later when `~BST()` recursively walks every `left`/`right` pointer and hits **freed memory (use-after-free / double-free segfault)**!
- **Forgotten `root` update:** Deleting the root in Case 1 or Case 2 left `root` pointing to freed memory.
- **Forgotten `child->parent` update:** In Case 2, bypassing `target` without updating `child->parent = target->parent` left a dangling `parent` pointer that crashes subsequent `remove()` or `successor()` calls.
- **Case 3 successor had a right child:** Deleting `succ` as if it were always a leaf drops `succ->right` (memory leak) or leaves dangling links!

### BST Complexity & The Worst-Case Skewed Tree
All BST operations (`search`, `minimum`, `maximum`, `insert`, `remove`) run in **$O(h)$** time, where $h$ is the tree's height:
- **Balanced shape:** $h = O(\log n)$ $\rightarrow$ all operations are $O(\log n)$.
- **Worst case (sorted insertions `10, 25, 36, 50, 80, 84, 91`):** The BST degenerates into a **linked list** of height $h = n - 1$!
```text
10
  \
   25
     \
      36
        \
         50
           \
            80
              \
               84
                 \
                  91
```
- **Worst-case complexity for every BST operation:** **$O(n)$ (linear)!**

---

## 7. Balanced BST & AVL Trees (Adelson-Velskii & Landis)

### The AVL Balance Invariant
An **AVL Tree** is a self-balancing Binary Search Tree where, for **every** node $v$:
$$|h(v.\text{left}) - h(v.\text{right})| \le 1$$
where $h(\text{NULL}) = -1$ and $h(\text{leaf}) = 0$.
- Define the **Balance Factor** (lecture `avl.cpp` convention):
  $$\text{bf}(v) = h(v.\text{right}) - h(v.\text{left}) \in \{-1, 0, +1\}$$
  - `-1` = left-heavy (`lh > rh`)
  - `0` = perfectly balanced (`lh == rh`)
  - `+1` = right-heavy (`rh > lh`)
  - `|rh - lh| > 1` ($\pm 2$) = **imbalance violation** $\rightarrow$ trigger rotation!
- Because balance is enforced after every `insert` and `remove`, the height is strictly bounded by $h < 1.44 \log_2(n + 2)$, guaranteeing **$O(\log n)$ worst-case** for `search`, `minimum`, `maximum`, `insert`, and `remove`!

### The 4 Imbalance Cases & Rotations

*(Note on terminology: the lecture slides describe the bend direction from the bottom/lean perspective as "left-right leaning" vs "right-left leaning"; the table below maps both standard textbook names and the exact slide examples so there is zero confusion!)*

| Imbalance Shape (Top-Down Path) | Slide Label | Example Keys | Fix Rotation | Before $\rightarrow$ After |
| :--- | :--- | :---: | :--- | :--- |
| **Left-Left (LL)** (`curr` left-heavy `-2`, left child `-1` or `0`) | Left leaning | `30 -> 20 -> 10` | **Single Right Rotate** at `30` | `30(20(10,_),_)` $\rightarrow$ `20(10, 30)` |
| **Right-Right (RR)** (`curr` right-heavy `+2`, right child `+1` or `0`) | Right leaning | `10 -> 20 -> 30` | **Single Left Rotate** at `10` | `10(_,20(_,30))` $\rightarrow$ `20(10, 30)` |
| **Right-Left (RL)** (`curr` right-heavy `+2`, right child `-1`) | Slide: "left-right leaning" | `10 -> right 20 -> left 15` | **Right-Left Rotate**: Right-rotate `20`, then Left-rotate `10` | `10(_,20(15,_))` $\rightarrow$ `10(_,15(_,20))` $\rightarrow$ `15(10, 20)` |
| **Left-Right (LR)** (`curr` left-heavy `-2`, left child `+1`) | Slide: "right-left leaning" | `10 -> left 5 -> right 8` | **Left-Right Rotate**: Left-rotate `5`, then Right-rotate `10` | `10(5(_,8),_)` $\rightarrow$ `10(8(5,_),_)` $\rightarrow$ `8(5, 10)` |

### Pointer Mechanics of Single Rotations (Preserving Subtrees!)

```text
    LEFT ROTATE at n                    RIGHT ROTATE at n
        n                                       n
       / \                                     / \
      A   r             ===>                  l   C
         / \            <===                 / \
        B   C                               A   B
                 r becomes new subtree root      l becomes new subtree root
                 B moves from r->left to n->right    B moves from l->right to n->left
```
> **Crucial BST Check:** Notice the inorder order is **unchanged**: `A < n < B < r < C` before and after `leftrotate(n)`, and `A < l < B < n < C` before and after `rightrotate(n)`!

### Full Lecture Insertion Trace: `10, 20, 30, 40, 50, 60, 70, 80, 71, 61, 51, 41, 31, 21, 11`

| Step | Insert | First Unbalanced Node (`dh > 1`) | Case | Rotation(s) Applied | Tree Root & Key Structure After |
| :---: | :---: | :---: | :---: | :--- | :--- |
| 1 | `10` | None | — | — | `10` |
| 2 | `20` | None | — | — | `10(_, 20)` |
| 3 | `30` | **`10`** (`lh=-1, rh=1`) | RR | `leftRotate(10)` | Root **`20`**: `20(10, 30)` |
| 4 | `40` | None | — | — | `20(10, 30(_, 40))` |
| 5 | `50` | **`30`** (`lh=-1, rh=1`) | RR | `leftRotate(30)` | `20(10, 40(30, 50))` |
| 6 | `60` | **`20`** (`lh=0, rh=2`) | RR | `leftRotate(20)` (`30` transfers to `20->right`) | Root **`40`**: `40(20(10, 30), 50(_, 60))` |
| 7 | `70` | **`50`** (`lh=-1, rh=1`) | RR | `leftRotate(50)` | `40(20(10, 30), 60(50, 70))` (perfect!) |
| 8 | `80` | None | — | — | `40(..., 60(50, 70(_, 80)))` |
| 9 | `71` | **`70`** (`lh=-1, rh=1`, `80` left-heavy) | RL | `rightRotate(80)` then `leftRotate(70)` | `40(..., 60(50, 71(70, 80)))` |
| 10 | `61` | **`60`** (`lh=0, rh=2`, `71` left-heavy) | RL | `rightRotate(71)` then `leftRotate(60)` | `40(20(10,30), 70(60(50,61), 71(_,80)))` |
| 11 | `51` | **`40`** (`lh=1, rh=3`, `70` left-heavy) | RL | `rightRotate(70)` then `leftRotate(40)` | Root **`60`**: `60(40(20(10,30), 50(_,51)), 70(61, 71(_,80)))` |
| 12 | `41` | None | — | — | `50` gets left child `41` |
| 13 | `31` | None | — | — | `30` gets right child `31` |
| 14 | `21` | None | — | — | `30` gets left child `21` |
| 15 | `11` | None | — | — | `10` gets right child `11` (all nodes balanced!) |

### Full Lecture Deletion Trace: `delete 80`
Starting from the tree after Step 15 (`root = 60`):
1. Search & delete leaf `80` (`71->right = NULL`).
2. Walk upward updating heights:
   - `71`: `lh = -1, rh = -1` $\rightarrow$ `h = 0` (balanced)
   - `70`: `lh = 0 (61), rh = 0 (71)` $\rightarrow$ `h = 1` (balanced)
   - **`60`**: `lh = 3 (subtree at 40), rh = 1 (subtree at 70)` $\rightarrow$ `|3 - 1| = 2` (**UNBALANCED — LL!** `40` has `lh = 2, rh = 1`, left-heavy!).
3. Apply **`rightRotate(60)`**:
   - **`40`** becomes the new root!
   - `60` becomes `40->right`.
   - `40`'s old right subtree (`50(41, 51)`) moves cleanly to `60->left`!
   - Result: `40(20(10(_,11), 30(21,31)), 60(50(41,51), 70(61,71)))` — completely balanced!

> **Important AVL Delete Rule:** On **insert**, at most **1** single or double rotation restores the entire tree (subtree height returns to its pre-insert value). On **delete**, a rotation can decrease the subtree height by 1, which may cause imbalances **further up** the ancestor chain — so you **must keep walking all the way to `root`**!

---

## 8. Splay Trees (Self-Adjusting BST)

### Motivation
In real workloads (80/20 rule / temporal locality), a small set of keys is accessed much more frequently than the rest. A **Splay Tree** does **not** store heights or balance factors — instead, **every time a node is accessed, it is moved to the root** using BST-preserving rotations called **splaying**!
- Frequently accessed keys naturally stay near the root $\rightarrow$ fast repeat lookups.
- **Amortized Complexity:** $O(\log n)$ per `access`, `insert`, `remove`, `split`, `join` (worst-case single operation can be $O(n)$, e.g. on a skewed chain, but splaying halves path lengths along the way!).

### The 3 Splay Cases (Let `x` = target node, `p` = parent, `g` = grandparent)

| Case | Condition | Rotations Performed |
| :--- | :--- | :--- |
| **1. Zig** (Single Rotation) | `p` is the **root** (`g == NULL`) | If `x == p->left`: `rightRotate(p)`. If `x == p->right`: `leftRotate(p)`. |
| **2. Zig-Zig** (Double — Same Side) | `x` and `p` are **both left** (or **both right**) children | **Rotate `g` FIRST, then rotate `p`!** (Rotating `g` first is what makes splay trees amortized $O(\log n)$ instead of $O(n)$!) |
| **3. Zig-Zag** (Double — Opposite Sides) | `x` is right child & `p` is left child (or vice versa) | **Rotate `p` FIRST, then rotate `g`** (identical to AVL LR / RL double rotation!). |

### Edge Cases in `access(i)`
- If `i` is already at the **root**: **no rotation** occurs.
- If `i` is **not in the tree**: splay the **most recent non-null node** visited before falling off to `NULL`!

### Splay Tree Operations (`join`, `split`, `insert`, `remove`)

1. **`join(t1, t2)`** *(assumes all keys in `t1` < all keys in `t2`)*:
   - `access` the **maximum** element in `t1` (splaying it to the root of `t1`).
   - Because it is the maximum of `t1`, the new root has **no right child** (`root->right == NULL`).
   - Attach `t2` as `t1->right`!
   - *Lecture Trace:* `t1 = 20(10, 30(25,_))`, `t2 = 40(35, 45)` $\rightarrow$ splay max `30` via left-rotate at `20` $\rightarrow$ `30(20(10,25), NULL)` $\rightarrow$ attach `t2`: `30(20(10,25), 40(35,45))`.

2. **`split(i)`** *(partition tree `t` into `t1` with keys $< i$ and `t2` with keys $> i$)*:
   - `access(i)` (brings `i`, or the closest key, to the root).
   - If `i > root->item`: break the **right** link (`t1 = root`, `t2 = root->right`, `root->right = NULL`).
   - If `i < root->item`: break the **left** link (`t1 = root->left`, `t2 = root`, `root->left = NULL`).
   - *(Note: slides show `split(25)` bringing `25` to root via zig-zag and splitting `t1 = 25(20(10,_), _)` and `t2 = 30(_, 40)`!)*

3. **`insert(i)`** *(Lecture Trace: `insert(33)` into `30(20(10,25), 40(35,45))`)*:
   - Call `split(33)`: `access(33)` stops at leaf `35` (last non-null node), splays `35` to root via zig-zag (`rightRotate(40)`, `leftRotate(30)`).
   - Since `33 < 35`, break left link of `35`: `t1 = 30(20(10,25), _)`, `t2 = 35(_, 40(_,45))`.
   - Create new root `33` with `left = t1` and `right = t2`!

4. **`remove(i)`** *(Lecture Trace: `remove(35)` from `33(30(20(10,25),_), 35(_,40(_,45)))`)*:
   - Call `access(35)` $\rightarrow$ zig (left-rotate `33`), so `35` becomes root with `L = 33(30(20(10,25),_), _)` and `R = 40(_, 45)`.
   - Delete root `35`, separating `L` and `R`.
   - Return `join(L, R)` $\rightarrow$ `33` is already max of `L` with no right child, so attach `R` as `33->right`!

---

## 9. Master Complexity Comparison (CMSC 123 Exam Quick Reference)

| Operation | Unsorted List | Sorted Array | Binary Tree (Unordered) | Unbalanced BST | AVL Tree | Splay Tree |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **Search** | $O(n)$ | $O(\log n)$ | $O(n)$ | $O(h)$ — Avg $O(\log n)$, Worst $O(n)$ | **$O(\log n)$ worst** | $O(\log n)$ amortized ($O(n)$ worst) |
| **Min / Max** | $O(n)$ | $O(1)$ | $O(n)$ | $O(h)$ — Worst $O(n)$ | **$O(\log n)$ worst** | $O(\log n)$ amortized |
| **Insert** | $O(1)$ | $O(n)$ | $O(n)$ (BFS) | $O(h)$ — Worst $O(n)$ | **$O(\log n)$ worst** | $O(\log n)$ amortized |
| **Delete** | $O(n)$ | $O(n)$ | $O(n)$ | $O(h)$ — Worst $O(n)$ | **$O(\log n)$ worst** | $O(\log n)$ amortized |
| **Traversals (All 4)** | $O(n)$ | $O(n)$ | $O(n)$ | $O(n)$ | $O(n)$ | $O(n)$ |
| **Space** | $O(n)$ | $O(n)$ | $O(n)$ | $O(n)$ | $O(n)$ (+ height/bf) | $O(n)$ (no balance field!) |
