# Part 2 — 05. Exam 2C Complexity Showdown (List vs. Unbalanced BST vs. AVL)

- **Exam Style:** Part 2C — Application + **Full Implementation-Dependent Complexity Proof** (modeled directly on CMSC 123 Exam 2C: *"code, then explain the time complexity in full across different underlying implementations!"*)

---

## Problem Statement

Implement `void kSmallestUnique(List &items, int k, Queue &out)` using ONLY public ADT operations (`List::getSize()`, `List::getItem(pos)`, `BST::insert(x)`, `BST::minimum()`, `BST::remove(x)`, `BST::isEmpty()`, `Queue::enqueue(x)`):
- Enqueues the **`k` smallest distinct integers** from `items` into the initially empty `Queue` `out` in ascending order (leaving `items` unmodified).
- **Written Analysis:** Explain in full the time complexity of your solution under every combination of:
  1. `List` implemented as an **Array / Vector** vs. a **Singly/Doubly Linked List**.
  2. `BST` (unique-key search structure) implemented as an **Unsorted Linked List**, **Sorted Array**, **Unbalanced BST**, or **AVL Tree**.

---

## Step-by-Step Operation Count Breakdown

Let $n = \text{items.getSize()}$ and $1 \le k \le n$. Our algorithm runs two phases:
1. **Phase 1 (Read `items` + Insert into `BST`):**
   - Calls `items.getItem(i)` **$n$ times** ($i = 0 \dots n - 1$).
   - Calls `tree.insert(x)` **$n$ times**.
2. **Phase 2 (Extract `k` Smallest):**
   - Calls `tree.minimum()` **$k$ times** and `tree.remove(m)` **$k$ times** (plus `out.enqueue(m)` in $O(1)$).

### Part A — Cost of Reading `items.getItem(i)` ($n$ calls)
- **Array / Vector `List`:** Each `getItem(i)` is $O(1)$ $\rightarrow$ total **$O(n)$**.
- **Linked List `List`:** `getItem(i)` walks from `head` taking $O(i)$ steps $\rightarrow$ $\sum_{i=0}^{n-1} i = \frac{n(n-1)}{2} =$ **$O(n^2)$**! *(Huge Exam 2C trap — even with an AVL tree, calling `getItem(i)` on a Linked List drags the whole function to $O(n^2)$!)*

### Part B — Cost of `BST` Operations ($n$ inserts + $k$ min/remove)

| Underlying Structure | `insert` ($\times n$) | `minimum` + `remove` ($\times k$) | Total Structure Time | Total with **Array List** | Total with **Linked List** |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **Unsorted Linked List** | $O(n)$ *(must check dups)* | $O(n)$ *(linear scan for min)* | $O(n^2 + kn) = O(n^2)$ | $O(n^2)$ | $O(n^2)$ |
| **Sorted Array** | $O(n)$ *(binary search + shift)* | $O(1) + O(n)$ *(shift left)* | $O(n^2)$ | $O(n^2)$ | $O(n^2)$ |
| **Unbalanced BST (Average)** | $O(\log n)$ | $O(\log n)$ | $O((n+k)\log n) = O(n \log n)$ | $O(n \log n)$ | $O(n^2)$ |
| **Unbalanced BST (Worst — sorted input!)** | $O(n)$ *(height $h=n-1$)* | $O(n)$ | **$O(n^2)$** | **$O(n^2)$** | $O(n^2)$ |
| **AVL Tree (Worst Case)** | **$O(\log n)$** | **$O(\log n)$** | **$O(n \log n)$** | **$O(n \log n)$** | $O(n^2)$ |

---

## Implementation
- **C++ Solution:** [05-complexity-comparison-showdown.cpp](05-complexity-comparison-showdown.cpp)
