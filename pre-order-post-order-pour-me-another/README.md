# Pre-Order, Post-Order, Pour Me Another (Traversals & Expression Trees)

Deep dive into the **four binary tree traversals** (recursive & iterative) and their classic compiler application: **Expression Trees**.

---

## 1. The Four Traversals on the Lecture Binary Tree

```text
            A
          /   \
         D     E
        / \   / \
       H   I J   L
          /   \
         P     Q
```

| Traversal | Rule | Output on Tree Above | Primary Use Case |
| :--- | :--- | :--- | :--- |
| **Preorder** | `Root -> Left -> Right` | `A D H I P E J Q L` | Cloning/serializing a tree, Prefix notation |
| **Inorder** | `Left -> Root -> Right` | `H D P I A J Q E L` | Sorted output of a BST, Infix notation |
| **Postorder** | `Left -> Right -> Root` | `H P I D Q J L E A` | Deleting a tree bottom-up, Postfix notation & evaluation |
| **Level Order** | Breadth-first (Queue) | `A D E H I J L P Q` | Shortest root-to-leaf path, level-by-level processing |

### Euler-Tour Visual Trick
Trace a continuous loop around the outside of the tree starting to the left of `A`:
- Record a node when passing its **left** $\rightarrow$ **Preorder**
- Record a node when passing **underneath** $\rightarrow$ **Inorder**
- Record a node when passing its **right** $\rightarrow$ **Postorder**

---

## 2. Expression Trees

Given infix expression `(a + b * c) + ((d * e + f) * g)`:

```text
                +
             /     \
           +         *
          / \       / \
         a   *     +   g
            / \   / \
           b   c *   f
                / \
               d   e
```

- **Preorder (Prefix):** `+ + a * b c * + * d e f g`
- **Inorder (Parenthesized Infix):** `((a + (b * c)) + (((d * e) + f) * g))`
- **Postorder (Postfix):** **`a b c * + d e * f + g * +`**

### How to Build from Postfix in $O(n)$ (Stack Algorithm)
1. Scan postfix tokens left-to-right.
2. **Operand:** push a leaf `ExprNode(token)` onto a stack.
3. **Operator:** pop `right = st.top()`, pop `left = st.top()`, create `ExprNode(op, left, right)`, and push back!
4. Final stack top is the root of the Expression Tree.

---

## Build & Run

```powershell
g++ -std=c++17 -Wall -Wextra pre-order-post-order-pour-me-another/traversals.cpp -o traversals.exe
.\traversals.exe

g++ -std=c++17 -Wall -Wextra pre-order-post-order-pour-me-another/expression-tree.cpp -o expr.exe
.\expr.exe
```

- **Traversals (Recursive + Iterative):** [`traversals.cpp`](traversals.cpp)
- **Expression Tree (Infix -> Postfix -> Tree -> Eval):** [`expression-tree.cpp`](expression-tree.cpp)
