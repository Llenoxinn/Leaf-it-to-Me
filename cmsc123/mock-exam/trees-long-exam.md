# CMSC 123 — Mock Long Exam: Trees (Binary Trees, BST, AVL & Applications)

- **Total Points:** 100 points (50 pts Implementation + 50 pts Application)
- **Recommended Time:** 90–120 minutes (closed notes, hand-written or plain text editor)
- **Format:** Mirrors the official CMSC 123 two-part Long Exam structure:
  - **Part 1 (50 pts):** Implement or modify internal data structure operations under explicit **twists and constraints**.
  - **Part 2 (50 pts):** Solve applied problems using **ONLY the public ADT operations** listed in the table — **never** access private pointers (`root`, `left`, `right`, `parent`).

---

## 1. (50 points) Implementation

Assume the following `node` definition is available for Parts **1A**, **1B**, and **1C**:

```cpp
struct node {
    int item;
    node* left;
    node* right;
    node* parent;
    node(int x, node* p = nullptr)
        : item(x), left(nullptr), right(nullptr), parent(p) {}
};
```

### A. `bool bst::insertUnique(int x)` — 15 points
Implement `insertUnique(int x)` for a parent-linked Binary Search Tree (`node* root; int size;`).
- The BST stores keys in strictly increasing inorder: all keys in the left subtree are `< key`, and all keys in the right subtree are `> key`.
- **Duplicates are NOT inserted.** If `x` is already in the tree, do not allocate a node, do not modify `size`, and return `false`. Otherwise insert `x`, link its `parent` pointer properly, increment `size`, and return `true`.
- **Constraints:**
  1. You are **NOT allowed** to call `search()` or any other member function.
  2. Your solution must run in **$O(h)$ time** (where $h$ is the tree height) and **$O(1)$ auxiliary space** (i.e., **iterative** — no recursion, no stacks/queues).

---

### B. `bst::~bst()` — 5 points
Implement the destructor of the parent-linked Binary Search Tree (`node* root; int size;`).
- **Constraints:**
  1. Must run in **$O(n)$ time** and **$O(1)$ extra space** (no recursion, no auxiliary `stack`, `queue`, or `vector`).
  2. You are **NOT allowed** to call `remove()` or any other helper function — implement the full deallocation directly inside `~bst()`.
  3. Set `root = nullptr` and `size = 0` when finished.

---

### C. `DualBST` (Two Independent BSTs in One Class) — 20 points
Implement a `DualBST` class that manages **two independent Binary Search Trees** inside a single class (`treeIndex == 1` selects the first BST; `treeIndex == 2` selects the second BST). Complete the class declaration (**5 points**) and implement the operations below:

```cpp
class DualBST {
private:
    // Add necessary data members to solve the problem (5 points)

public:
    DualBST();
    ~DualBST();                              // Implement this as well (5 points)
    void insert(int treeIndex, int data);    // 5 points (duplicates go right, or ignore dups - state which)
    int extractMin(int treeIndex);           // 5 points - removes & returns the minimum key in that BST
};
```

- For both `insert` and `extractMin`, accept `treeIndex` (`1` or `2`).
- `extractMin(treeIndex)` must delete the minimum node cleanly (properly promoting its right child, if any, and updating `root`/`parent`/`size`) and return the removed integer.
- Both `insert` and `extractMin` must run in **$O(h)$ time** and **$O(1)$ extra space**, and `~DualBST()` must free **every** node from **both** trees with zero memory leaks.

---

### D. AVL Node Rotation & Rebalancing — 10 points
Consider an AVL Tree node with cached `height` (where a leaf has `height = 0` and `nullptr` has height `-1`):

```cpp
struct avlNode {
    int item;
    int height;
    avlNode* left;
    avlNode* right;
    avlNode(int x) : item(x), height(0), left(nullptr), right(nullptr) {}
};
```

Assume `int h(avlNode* t)` returns `t ? t->height : -1`, and `int bf(avlNode* t)` returns `h(t->left) - h(t->right)` (balance factor).
Implement:
1. `avlNode* rightRotate(avlNode* y)` — performs a single right rotation around `y`, updates heights of the rotated nodes in the correct order, and returns the new subtree root.
2. `avlNode* leftRotate(avlNode* x)` — performs a single left rotation around `x`, updates heights in the correct order, and returns the new subtree root.
3. `avlNode* rebalance(avlNode* u)` — updates `u->height` and fixes all **four** AVL imbalance cases (**LL**, **LR**, **RR**, **RL**) using `leftRotate` and `rightRotate`, returning the balanced subtree root in **$O(1)$ time**.

---

## 2. (50 points) Application

Given the operations below available for the **`BST` / `AVL`**, **Queue**, **Stack**, and **List** ADTs, implement the following functions. You may use one or more ADTs (or a combination of them) in your solutions. **Assume all ADTs also have `getSize()` and `isEmpty()`, and you may ONLY use the public operations listed below.**

| `BST` / `AVL` (Unique Keys) | `Queue` | `Stack` | `List` |
| :--- | :--- | :--- | :--- |
| `insert(x)` | `enqueue(x)` | `push(x)` | `insert(x, pos)`, `push_front(x)`, `push_back(x)` |
| `remove(x)` | `dequeue()` | `pop()` | `erase(pos)`, `pop_front()`, `pop_back()` |
| `search(x)` $\rightarrow$ `bool` | `front()`, `rear()` | `top()` | `getItem(pos)` |
| `minimum()`, `maximum()` | `getSize()`, `isEmpty()` | `getSize()`, `isEmpty()` | `getSize()`, `isEmpty()` |
| `successor(x)`, `predecessor(x)` *(2D only)* | | | |

*(Note: For **2A, 2B, 2C**, assume `BST` only has `insert`, `remove`, `search`, `minimum`, `maximum`, `getSize`, `isEmpty` — no `successor`/`predecessor`. For **2D**, `successor(x)` and `predecessor(x)` are also available, returning whether a successor/predecessor exists or using a sentinel / `hasSuccessor` helper.)*

---

### A. `void rangeExtract(BST& T, int lo, int hi, List& result)` — 15 points
Given a `BST` `T`, two integers `lo` and `hi` (`lo <= hi`), and an initially empty `List` `result`, populate `result` with all elements `x` in `T` such that `lo <= x <= hi` in **strictly increasing order**.
- Example: If `T` contains `{15, 4, 22, 8, 12, 30, 19}` and `lo = 8, hi = 20`, `result` becomes `[8, 12, 15, 19]`.
- **Constraint:** When `rangeExtract` finishes, `T` must still contain its **exact original elements** (non-destructive!).

---

### B. `bool hasSameElements(BST& A, BST& B)` — 10 points
Write a function that returns `true` if `BST` `A` and `BST` `B` contain the **exact same integers**, and `false` otherwise.
- **Constraints:**
  1. Use ONLY the public `BST` and `Queue` operations listed in the table.
  2. When the function finishes, **both `A` and `B` must be restored** to their original contents (even when returning `false` early!).

---

### C. `bool isContiguousRange(BST& T)` + Full Complexity Analysis — 10 points
Write a function `isContiguousRange(BST& T)` that returns `true` if the $n$ unique integers stored in `T` form a **contiguous sequence of consecutive integers** (i.e., `min, min+1, min+2, ..., min+n-1` with no gaps), and `false` otherwise. (Return `true` for an empty or 1-element `T`, and do **not** destroy `T`!)
- Example: `{10, 8, 9, 11}` $\rightarrow$ `true` (forms `8, 9, 10, 11`). `{10, 8, 12, 11}` $\rightarrow$ `false` (missing `9`).
- **Written Analysis (Mandatory for full credit):** What is the **time complexity** of your solution if `T` is implemented using:
  1. an **Unsorted Linked List**,
  2. a **Sorted Array / Vector**,
  3. an **Unbalanced BST** (both average case and worst case), and
  4. an **AVL Tree**?
  
  **Explain in full.**

---

### D. The Capitol's Forest Arena (Dynamic Closest-Rating Matchmaking) — 15 points
Instead of randomly drawing tributes from a bowl, the Capitol organizes a dynamic training arena where $n$ tributes arrive one by one in a `Queue<int> arrivals`, each carrying a **distinct integer combat rating** `r`.

Whenever a new tribute with rating `r` arrives:
1. Look at all **currently waiting tributes** in the arena.
2. Find the waiting tribute whose rating `w` is **closest to `r`** (minimizing `|w - r|`; if there is a tie between a smaller and larger rating, choose the **smaller** rating).
3. If such a waiting tribute exists **and** `|w - r| <= D` (where `D >= 0` is the maximum allowed skill gap):
   - Pair `r` and `w` together for a duel — **remove `w` from the waiting pool** (neither `r` nor `w` stays in the waiting pool).
4. Otherwise (the waiting pool is empty, or the closest tribute is farther than `D`):
   - Add `r` to the waiting pool.

Write a function `void arenaSurvivors(Queue<int>& arrivals, int D, Queue<int>& survivors)` that populates the initially empty `Queue<int>` `survivors` with all **unpaired surviving tributes** remaining in the waiting pool after all $n$ arrivals have been processed, ordered in **strictly increasing rating order**.
- You may use an **`AVL` Tree ADT** (with `insert`, `remove`, `search`, `minimum`, `maximum`, `successor`, `predecessor`, `getSize`, `isEmpty`) and **`Queue`** ADTs.
- **Constraint:** Your solution must run in **$O(n \log n)$ time or better**!

*(Hint: How can `insert(r)` + `predecessor(r)` + `successor(r)` find the two nearest neighbors of `r` in $O(\log n)$ time?)*

---

**Ready to grade yourself?** Open [trees-long-exam-solutions.md](trees-long-exam-solutions.md) **only after** writing out all your code and complexity explanations!
