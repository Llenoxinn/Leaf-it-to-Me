# Part 2 — 02. Binary Tree Level Stats & Zigzag Order (Queue + Stack ADTs)

- **Exam Style:** Part 2 — Application (combining `Queue` and `Stack` ADTs with tree traversal!)
- **Allowed ADTs:** `Queue` (`enqueue`, `dequeue`, `front`, `isEmpty`, `getSize`) + `Stack` (`push`, `pop`, `top`, `isEmpty`).

---

## Problem Statement

Given the root of a binary tree and an initially empty output `Queue` `out`:
1. **`void maxPerLevel(Node *root, Queue &out)`**: Enqueue the maximum value at each depth into `out` using ONLY a `Queue` ADT.
2. **`void zigzagOrder(Node *root, Queue &out)`**: Enqueue nodes into `out` alternating **left-to-right** on even depths (`0, 2, 4...`) and **right-to-left** on odd depths (`1, 3, 5...`) using a `Queue` + `Stack` ADT (no `std::reverse`!).

---

## How to Approach This Using Queue + Stack ADTs
- Snapshot `int sz = q.getSize();` at the start of every level.
- On **even levels (`leftToRight == true`)**: append `curr->item` directly to output.
- On **odd levels (`leftToRight == false`)**: push `curr->item` onto a `Stack` ADT, then pop all items from the `Stack` into the output after finishing the level — LIFO reverses the layer cleanly in $O(\text{sz})$!
- Toggle `leftToRight = !leftToRight;` after every layer.

---

## Complexity
- **Time:** $O(n)$ — every node enters the queue once and enters/leaves the stack at most once.
- **Space:** $O(w) \le O(n)$ where $w$ is the widest level.

---

## Implementation
- **C++ Solution:** [02-tree-level-stats-and-zigzag-adt.cpp](02-tree-level-stats-and-zigzag-adt.cpp)
