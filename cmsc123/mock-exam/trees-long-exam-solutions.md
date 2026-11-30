# CMSC 123 — Mock Long Exam: Complete Solutions, Traces & Grading Rubric

Compare your hand-written solutions against the reference answers below. Pay close attention to **constraint compliance**, **edge cases** (empty tree, single-node tree, root deletion, duplicate keys, restoring ADTs on early exit), and **complete complexity proofs**!

---

## Part 1: Implementation Solutions (50 points)

### 1A. `bool bst::insertUnique(int x)` — 15 points

#### Reference C++ Solution
```cpp
bool bst::insertUnique(int x) {
    if (root == nullptr) {
        root = new node(x, nullptr);
        size++;
        return true;
    }

    node* cur = root;
    node* par = nullptr;

    while (cur != nullptr) {
        par = cur;
        if (x == cur->item) {
            return false;            // duplicate detected in the same pass!
        } else if (x < cur->item) {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }

    node* fresh = new node(x, par);  // link parent pointer!
    if (x < par->item) {
        par->left = fresh;
    } else {
        par->right = fresh;
    }
    size++;
    return true;
}
```

#### Complexity & Trace
- **Time:** $O(h)$ — follows a single root-to-leaf path (`h` comparisons at most).
- **Auxiliary Space:** $O(1)$ — only `cur`, `par`, and `fresh` pointers; zero recursion.
- **Grading Breakdown (15 pts):**
  - Empty-tree base case (`root == nullptr`, `parent = nullptr`, `size++`): **3 pts**
  - Iterative walk tracking `par` and `cur` with no `search()` call: **5 pts**
  - Rejecting duplicates (`x == cur->item` returns `false` without allocating or incrementing `size`): **4 pts**
  - Attaching `fresh` to `par->left` / `par->right`, setting `fresh->parent = par`, `size++`, returning `true`: **3 pts**
- **Common Traps:** Calling `if (search(x)) return false;` violates the prompt! Using recursion violates $O(1)$ auxiliary space ($O(h)$ call stack)!

---

### 1B. `bst::~bst()` — 5 points

#### Reference C++ Solution ($O(n)$ Time, $O(1)$ Space, No Recursion, No Helpers)
```cpp
bst::~bst() {
    node* cur = root;
    while (cur != nullptr) {
        if (cur->left != nullptr) {
            cur = cur->left;                // descend left first
        } else if (cur->right != nullptr) {
            cur = cur->right;               // else descend right
        } else {
            // cur is a leaf -> unlink from parent, climb up, delete leaf
            node* par = cur->parent;
            if (par != nullptr) {
                if (par->left == cur) par->left = nullptr;
                else                  par->right = nullptr;
            }
            delete cur;
            cur = par;
        }
    }
    root = nullptr;
    size = 0;
}
```

#### Why This Works & Complexity Proof
- Every edge in the tree is traversed **at most twice** (once going down, once climbing back to `par` after pruning the leaf).
- Therefore, total loop steps $\le 2n - 1 = \mathbf{O(n)}$ time, using only two pointers (`cur`, `par`) = **$\mathbf{O(1)}$ extra space**!
- **Alternative $O(1)$-space technique (Right-Rotation Spine Flattening — works even *without* `parent` pointers!):**
  ```cpp
  while (root != nullptr) {
      if (root->left != nullptr) {
          node* L = root->left;
          root->left = L->right;
          L->right = root;
          root = L;
      } else {
          node* nxt = root->right;
          delete root;
          root = nxt;
      }
  }
  size = 0;
  ```
  Each left-child rotation moves one node onto the right spine at most once, so it is also **$O(n)$ time and $O(1)$ space**!
- **Grading Breakdown (5 pts):**
  - Correctly frees all nodes in $O(n)$ time without calling `remove()` or any helper: **2 pts**
  - Strictly $O(1)$ extra space (no recursion, no `stack`/`queue`): **2 pts**
  - Unlinks child from `par` before `delete` (avoiding dangling pointer re-entry!) and resets `root = nullptr; size = 0;`: **1 pt**

---

### 1C. `DualBST` (Two Independent BSTs in One Class) — 20 points

#### Reference C++ Solution
```cpp
class DualBST {
private:
    node* root1;
    node* root2;
    int size1;
    int size2;

public:
    DualBST() : root1(nullptr), root2(nullptr), size1(0), size2(0) {}

    ~DualBST() {
        node* roots[2] = {root1, root2};
        for (int i = 0; i < 2; i++) {
            node* cur = roots[i];
            while (cur != nullptr) {
                if (cur->left != nullptr) {
                    cur = cur->left;
                } else if (cur->right != nullptr) {
                    cur = cur->right;
                } else {
                    node* par = cur->parent;
                    if (par != nullptr) {
                        if (par->left == cur) par->left = nullptr;
                        else                  par->right = nullptr;
                    }
                    delete cur;
                    cur = par;
                }
            }
        }
        root1 = root2 = nullptr;
        size1 = size2 = 0;
    }

    // Duplicates are placed in the right subtree (or ignored — state clearly!).
    void insert(int treeIndex, int data) {
        if (treeIndex != 1 && treeIndex != 2) return;
        node*& root = (treeIndex == 1) ? root1 : root2;
        int& sz     = (treeIndex == 1) ? size1 : size2;

        if (root == nullptr) {
            root = new node(data, nullptr);
            sz++;
            return;
        }
        node* cur = root;
        node* par = nullptr;
        while (cur != nullptr) {
            par = cur;
            if (data < cur->item) cur = cur->left;
            else                  cur = cur->right;
        }
        node* fresh = new node(data, par);
        if (data < par->item) par->left = fresh;
        else                  par->right = fresh;
        sz++;
    }

    // Removes and returns the minimum key from the chosen BST in O(h) time, O(1) space.
    int extractMin(int treeIndex) {
        if (treeIndex != 1 && treeIndex != 2) return -1; // or throw
        node*& root = (treeIndex == 1) ? root1 : root2;
        int& sz     = (treeIndex == 1) ? size1 : size2;
        if (root == nullptr) return -1;

        node* cur = root;
        while (cur->left != nullptr) {
            cur = cur->left;
        }

        int minVal = cur->item;
        node* rightChild = cur->right;

        if (cur == root) {
            root = rightChild;
            if (root != nullptr) root->parent = nullptr;
        } else {
            cur->parent->left = rightChild;
            if (rightChild != nullptr) rightChild->parent = cur->parent;
        }

        delete cur;
        sz--;
        return minVal;
    }
};
```

#### Grading Breakdown (20 pts)
- **Class declaration (5 pts):** Separate `root1`, `root2`, `size1`, `size2` (or `node* roots[2]; int sizes[2];`) + constructor initializing all to `nullptr`/`0`.
- **`~DualBST()` (5 pts):** Frees **both** trees completely with no leaks and resets pointers/sizes.
- **`insert(int treeIndex, int data)` (5 pts):** Routes cleanly by `treeIndex`, handles empty tree, maintains `parent` and `size` in $O(h)$ time, $O(1)$ space.
- **`extractMin(int treeIndex)` (5 pts):** Walks `cur->left` to leftmost node, promotes `cur->right` cleanly for **both** `cur == root` and `cur != root`, updates `rightChild->parent`, deletes `cur`, decrements `size`, returns `minVal`.
- **Classic Trap in `extractMin`:** Forgetting the case where the **root itself is the minimum** (it has no left child, so `cur == root` and `cur->parent == nullptr` — dereferencing `cur->parent->left` would **segfault**!).

---

### 1D. AVL Node Rotations & Rebalancing — 10 points

#### Reference C++ Solution
```cpp
int maxInt(int a, int b) { return (a > b) ? a : b; }
int h(avlNode* t)        { return t ? t->height : -1; }
int bf(avlNode* t)       { return t ? h(t->left) - h(t->right) : 0; }

avlNode* rightRotate(avlNode* y) {
    avlNode* x  = y->left;
    avlNode* T2 = x->right;

    // Perform rotation
    x->right = y;
    y->left  = T2;

    // Update heights BOTTOM-UP: y FIRST (now lower), then x (new root)!
    y->height = 1 + maxInt(h(y->left), h(y->right));
    x->height = 1 + maxInt(h(x->left), h(x->right));
    return x;
}

avlNode* leftRotate(avlNode* x) {
    avlNode* y  = x->right;
    avlNode* T2 = y->left;

    // Perform rotation
    y->left  = x;
    x->right = T2;

    // Update heights BOTTOM-UP: x FIRST (now lower), then y (new root)!
    x->height = 1 + maxInt(h(x->left), h(x->right));
    y->height = 1 + maxInt(h(y->left), h(y->right));
    return y;
}

avlNode* rebalance(avlNode* u) {
    if (u == nullptr) return nullptr;
    u->height = 1 + maxInt(h(u->left), h(u->right));
    int balance = bf(u);

    // Left-heavy (bf > +1)
    if (balance > 1) {
        if (bf(u->left) < 0) {           // LR case: double rotation!
            u->left = leftRotate(u->left);
        }
        return rightRotate(u);           // LL case (and step 2 of LR)
    }

    // Right-heavy (bf < -1)
    if (balance < -1) {
        if (bf(u->right) > 0) {          // RL case: double rotation!
            u->right = rightRotate(u->right);
        }
        return leftRotate(u);            // RR case (and step 2 of RL)
    }

    return u;
}
```

#### Visual Sanity Check (Right Rotation)
```text
        y                      x
       / \    rightRotate     / \
      x   T3  ==========>    T1  y
     / \                        / \
    T1  T2                     T2  T3
```
Inorder before: `T1 < x < T2 < y < T3`. Inorder after: `T1 < x < T2 < y < T3` (BST property preserved!).

#### Grading Breakdown (10 pts)
- `rightRotate` pointer rewiring + bottom-up height update (`y` before `x`): **3 pts**
- `leftRotate` pointer rewiring + bottom-up height update (`x` before `y`): **3 pts**
- `rebalance` updating `u->height` and handling all 4 cases (`LL`, `LR`, `RR`, `RL`) in $O(1)$: **4 pts**
- **Classic Trap:** Updating `x->height` *before* `y->height` in `rightRotate` computes a stale height for `x`!

---

## Part 2: Application Solutions (50 points)

### 2A. `List rangeExtract(BST& T, int lo, int hi)` — 15 points

#### Reference C++ Solution (Strictly Public ADT Ops, Non-Destructive)
```cpp
List rangeExtract(BST& T, int lo, int hi) {
    List result;
    Queue backup;

    // Drain T in strictly increasing order using repeated minimum() + remove()
    while (!T.isEmpty()) {
        int x = T.minimum();
        T.remove(x);
        backup.enqueue(x);

        if (x >= lo && x <= hi) {
            result.push_back(x);
        }
    }

    // Restore T to its exact original contents!
    while (!backup.isEmpty()) {
        T.insert(backup.front());
        backup.dequeue();
    }

    return result;
}
```

#### Subtle Optimization Note (Bonus Thinking!)
- Notice we can stop early once `x > hi`? If we stop early, we only extracted elements $\le hi$ into `backup`, so restoring `backup` STILL restores `T` completely — and skips extracting elements $> hi$!
  ```cpp
  while (!T.isEmpty()) {
      int x = T.minimum();
      if (x > hi) break;
      T.remove(x);
      backup.enqueue(x);
      if (x >= lo) result.push_back(x);
  }
  ```
- **Restore trap (worth knowing for BSTs):** Re-inserting `backup` in sorted order restores the exact **set of elements**, though on an *unbalanced* BST sorted re-insertion creates a right-skewed shape. Under the ADT contract ("exact original set of elements"), `backup` Queue restoration is 100% valid (and if `T` is an AVL Tree, it remains balanced!).
- **Complexity:** On a balanced BST/AVL, $O(n \log n)$ time and $O(n)$ space.
- **Grading Breakdown (15 pts):**
  - Strictly public ADT ops only (zero pointer access): **4 pts**
  - Extracts elements in strictly increasing order (`minimum()` + `remove()`): **4 pts**
  - Filters `x >= lo && x <= hi` into `result.push_back(x)`: **3 pts**
  - Restores `T` completely before returning: **4 pts**

---

### 2B. `bool hasSameElements(BST& A, BST& B)` — 10 points

#### Reference C++ Solution (Non-Destructive, Even on Early Mismatch!)
```cpp
bool hasSameElements(BST& A, BST& B) {
    if (A.getSize() != B.getSize()) {
        return false; // O(1) fast path; neither tree touched!
    }

    Queue backA, backB;
    bool equal = true;

    while (!A.isEmpty()) {
        int x = A.minimum();
        int y = B.minimum();
        A.remove(x);
        B.remove(y);
        backA.enqueue(x);
        backB.enqueue(y);

        if (x != y) {
            equal = false;
            break; // stop comparing, MUST still restore both A and B below!
        }
    }

    while (!backA.isEmpty()) {
        A.insert(backA.front());
        backA.dequeue();
    }
    while (!backB.isEmpty()) {
        B.insert(backB.front());
        backB.dequeue();
    }

    return equal;
}
```

#### Grading Breakdown (10 pts)
- Fast size check (`A.getSize() != B.getSize()`): **2 pts**
- Pairwise comparison of `A.minimum()` vs `B.minimum()` via ADT ops only: **4 pts**
- Restoring **both** `A` and `B` even when a mismatch occurs early (NOT returning `false` directly inside the `while` loop!): **4 pts**
- **Alternative approach:** Drain only `A` into `backA` and check `B.search(x)` for each `x` (when `A.getSize() == B.getSize()` and keys are unique, every element of `A` being in `B` implies `A == B`, and you don't even have to mutate `B`!). Both approaches earn full credit!

---

### 2C. `bool isContiguousRange(BST& T)` + Full Complexity Analysis — 10 points

#### Reference C++ Solution (5 pts)
Two super clean ADT-only solutions earn full credit — notice how Solution 1 is dramatically faster!

**Solution 1 (Best — $O(1)$ calls to `minimum`/`maximum` + `getSize`, $O(n)$ `search` calls? Even better: since keys in `T` are UNIQUE, $n$ unique integers form a contiguous range if and only if `T.maximum() - T.minimum() + 1 == T.getSize()`!!)**

WAIT A SECOND — pause and verify that mathematical theorem!
- Suppose `T` stores $n \ge 1$ **unique** integers.
- Let $m = \min(T)$ and $M = \max(T)$.
- Every element $x \in T$ satisfies $m \le x \le M$.
- The number of distinct integers in $[m, M]$ is $M - m + 1$.
- By the Pigeonhole Principle, $n$ distinct integers fit inside $[m, M]$ if and only if $n \le M - m + 1$, with **equality if and only if EVERY integer in $[m, M]$ is present in `T`!**
- Let's double-check with the examples:
  - `{10, 8, 9, 11}`: `min = 8`, `max = 11`, `size = 4` $\rightarrow$ `11 - 8 + 1 == 4` $\rightarrow$ **`true`**!
  - `{10, 8, 12, 11}`: `min = 8`, `max = 12`, `size = 4` $\rightarrow$ `12 - 8 + 1 = 5 != 4` $\rightarrow$ **`false`**!

```cpp
// Solution 1 (Optimal — uses unique-key invariant; does not even mutate T!):
bool isContiguousRange(BST& T) {
    if (T.getSize() <= 1) return true;
    int lo = T.minimum();
    int hi = T.maximum();
    return (hi - lo + 1) == T.getSize();
}
```

**Solution 2 (General — even if duplicates were possible, or via explicit scan with `search`):**
```cpp
// Solution 2 (Explicit search for every integer from lo to lo + n - 1):
bool isContiguousRange_Scan(BST& T) {
    int n = T.getSize();
    if (n <= 1) return true;
    int lo = T.minimum();
    for (int i = 0; i < n; i++) {
        if (!T.search(lo + i)) return false;
    }
    return true;
}
```

#### Full Written Time Complexity Analysis (5 pts — Mandatory!)

Let $n = \text{T.getSize()}$ be the number of stored elements.

##### Analysis for **Solution 1** (`minimum()`, `maximum()`, `getSize()` — 1 call each):
| Underlying Implementation | `minimum()` | `maximum()` | `getSize()` | **Total Time** | Full Explanation |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **1. Unsorted Linked List** | $O(n)$ | $O(n)$ | $O(1)$ | **$O(n)$** | Without ordering, finding the minimum and maximum each requires a full linear traversal of all $n$ nodes ($2n$ steps $\in O(n)$). |
| **2. Sorted Array / Vector** | $O(1)$ | $O(1)$ | $O(1)$ | **$O(1)$** | Elements are sorted in contiguous memory, so `minimum()` is `arr[0]` and `maximum()` is `arr[n-1]` — constant time! |
| **3. Unbalanced BST** | Avg $O(\log n)$ / **Worst $O(n)$** | Avg $O(\log n)$ / **Worst $O(n)$** | $O(1)$ | **Avg $O(\log n)$ / Worst $O(n)$** | `minimum()` walks left to depth $h$ and `maximum()` walks right to depth $h$. On a roughly balanced BST, $h = O(\log n)$. On a degenerate/skewed BST (e.g., keys inserted in sorted order), $h = n - 1$, so walking to the min or max takes $O(n)$. |
| **4. AVL Tree** | $O(\log n)$ | $O(\log n)$ | $O(1)$ | **$O(\log n)$ worst-case** | AVL enforces $|bf(u)| \le 1$ at every node via rotations, guaranteeing height $h \le 1.44 \log_2(n + 2) = O(\log n)$ even on sorted insertions. |

##### Analysis for **Solution 2** (1 `minimum()` call + up to $n$ calls to `search()`):
| Underlying Implementation | 1 $\times$ `minimum()` | $n \times$ `search()` | **Total Time** | Full Explanation |
| :--- | :---: | :---: | :---: | :--- |
| **1. Unsorted Linked List** | $O(n)$ | $n \times O(n)$ | **$O(n^2)$** | Each `search` linearly scans up to $n$ nodes; repeating up to $n$ times yields $O(n^2)$. |
| **2. Sorted Array / Vector** | $O(1)$ | $n \times O(\log n)$ | **$O(n \log n)$** | `minimum()` reads index `0` in $O(1)$, and each `search` uses binary search in $O(\log n)$, totaling $O(n \log n)$. |
| **3. Unbalanced BST** | $O(h)$ | $n \times O(h)$ | **Avg $O(n \log n)$ / Worst $O(n^2)$** | Each `search` descends height $h$. Average $h = O(\log n) \Rightarrow O(n \log n)$; worst-case skewed chain $h = n - 1 \Rightarrow n \times O(n) = O(n^2)$! |
| **4. AVL Tree** | $O(\log n)$ | $n \times O(\log n)$ | **$O(n \log n)$ worst-case** | Guaranteed height $h = O(\log n)$ bounds every `search` to $O(\log n)$, so $n$ searches take $O(n \log n)$ worst-case. |

*(Both Solution 1 and Solution 2 earn full 10/10 marks as long as your written complexity table accurately matches the exact code YOU wrote!)*

---

### 2D. The Capitol's Forest Arena (`arenaSurvivors`) — 15 points

#### Key Insight (Why AVL + `predecessor`/`successor` Hits $O(n \log n)$!)
When a new tribute with rating `r` arrives:
- If the waiting `AVL` pool is empty, just `pool.insert(r)`.
- Otherwise, temporarily **`pool.insert(r)`**!
- Because `r` is now positioned in sorted order inside the AVL tree, the **only two candidates** for the closest waiting tribute are:
  1. `pred = pool.predecessor(r)` (largest waiting rating `< r`, if `r != pool.minimum()`), and
  2. `succ = pool.successor(r)` (smallest waiting rating `> r`, if `r != pool.maximum()`).
- Compare `|r - pred|` vs. `|succ - r|` (ties broken in favor of `pred`, since `pred < succ`!).
- Let `best` be the closer neighbor:
  - If `|r - best| <= D`: we have a duel! Call `pool.remove(r)` AND `pool.remove(best)`!
  - Otherwise: leave `r` inside `pool` (it is now waiting!).
- After all $n$ arrivals are processed, drain `pool` via repeated `minimum()` + `remove()` into the output `Queue<int> survivors`!

#### Reference C++ Solution
```cpp
Queue<int> arenaSurvivors(Queue<int> arrivals, int D) {
    AVL pool;

    while (!arrivals.isEmpty()) {
        int r = arrivals.front();
        arrivals.dequeue();

        if (pool.isEmpty()) {
            pool.insert(r);
            continue;
        }

        // Insert r temporarily so predecessor(r) and successor(r) give its 2 nearest neighbors!
        pool.insert(r);

        bool hasPred = (r != pool.minimum());
        bool hasSucc = (r != pool.maximum());

        int best = -1;
        int bestDiff = D + 1; // sentinel > D

        if (hasPred) {
            int p = pool.predecessor(r);
            int diff = r - p; // positive since p < r
            if (diff <= D) {
                best = p;
                bestDiff = diff;
            }
        }
        if (hasSucc) {
            int s = pool.successor(r);
            int diff = s - r; // positive since s > r
            // Strictly < bestDiff so ties favor the smaller rating (pred)!
            if (diff <= D && diff < bestDiff) {
                best = s;
                bestDiff = diff;
            }
        }

        if (bestDiff <= D) {
            // Pair matched: remove both r and best from the waiting pool
            pool.remove(r);
            pool.remove(best);
        }
        // Else: leave r in pool as a waiting tribute!
    }

    // Output all remaining survivors in strictly increasing order
    Queue<int> survivors;
    while (!pool.isEmpty()) {
        int x = pool.minimum();
        pool.remove(x);
        survivors.enqueue(x);
    }
    return survivors;
}
```

#### Dry-Run Trace (`arrivals = [50, 20, 47, 52, 23, 25]`, `D = 4`)
| Arrival `r` | `pool` before | `pred` / `succ` of `r` | Best Match (`<= 4`) | Action | `pool` after |
| :---: | :--- | :--- | :---: | :--- | :--- |
| `50` | `{}` | none | none | insert `50` | `{50}` |
| `20` | `{50}` | `succ = 50` (diff 30) | none | keep `20` | `{20, 50}` |
| `47` | `{20, 50}` | `pred=20` (27), `succ=50` (3) | **`50`** (diff 3) | duel `(47, 50)` $\rightarrow$ remove both | `{20}` |
| `52` | `{20}` | `pred=20` (32) | none | keep `52` | `{20, 52}` |
| `23` | `{20, 52}` | `pred=20` (3), `succ=52` (29) | **`20`** (diff 3) | duel `(23, 20)` $\rightarrow$ remove both | `{52}` |
| `25` | `{52}` | `succ=52` (27) | none | keep `25` | `{25, 52}` |

- Final returned `Queue`: **`[25, 52]`** (strictly increasing!).

#### Complexity Proof
- Each of the $n$ arrivals performs at most **1 `insert`**, **1 `minimum`**, **1 `maximum`**, **1 `predecessor`**, **1 `successor`**, and **2 `remove`s** on the `AVL` tree.
- Because `AVL` guarantees height $O(\log n)$, every single AVL operation takes **$O(\log n)$ worst-case time**.
- Draining the $\le n$ remaining survivors takes at most $n \times O(\log n)$ time.
- **Total Time:** **$O(n \log n)$ worst-case** (beats the $O(n^2)$ naive Queue/List scan and satisfies the prompt's bound!).
- **Total Space:** **$O(n)$** for the AVL pool and survivor queue.

#### Grading Breakdown (15 pts)
- Using `AVL` (not unbalanced `BST` — unbalanced BST would degrade to $O(n^2)$ worst-case on sorted ratings!) and public ADT ops only: **3 pts**
- Finding both `predecessor` and `successor` safely (checking `r != minimum()` and `r != maximum()` before calling `predecessor`/`successor`!): **5 pts**
- Tie-breaking (`diff < bestDiff` so smaller rating wins) and checking `<= D`, removing both `r` and `best` on match: **4 pts**
- Returning remaining survivors in strictly increasing order via `minimum()` + `remove()` within $O(n \log n)$: **3 pts**

---

## Self-Grading Score Card

| Section | Max Points | Your Score | Notes / Mistakes to Fix |
| :--- | :---: | :---: | :--- |
| **1A.** `bst::insertUnique` | 15 | / 15 | |
| **1B.** `bst::~bst()` ($O(1)$ space) | 5 | / 5 | |
| **1C.** `DualBST` | 20 | / 20 | |
| **1D.** AVL Rotations & `rebalance` | 10 | / 10 | |
| **2A.** `rangeExtract` | 15 | / 15 | |
| **2B.** `hasSameElements` | 10 | / 10 | |
| **2C.** `isContiguousRange` + Complexity | 10 | / 10 | |
| **2D.** `arenaSurvivors` ($O(n \log n)$) | 15 | / 15 | |
| **TOTAL** | **100** | **/ 100** | Target: **85+** before exam day! |
