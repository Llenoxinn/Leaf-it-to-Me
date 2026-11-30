# Part 1 — 06. Splay Tree (`access`, `split`, `join`, `insert`, `remove`)

- **Exam Style:** Part 1 — Implementation (covers lecture slides 415–491)
- **Twists & Constraints:**
  1. Zero height or balance-factor fields on nodes (only `item`, `left`, `right`, `parent`).
  2. Implement true **Zig-Zig** (rotate grandparent `g` FIRST, then parent `p`) and **Zig-Zag** (rotate `p` FIRST, then `g`) — NOT naive repeated single rotations!
  3. Implement `insert(x)` via **`split(x)`** and `remove(x)` via **`access(x)` + `join(L, R)`**.

---

## Why Rotating Grandparent First in Zig-Zig Matters
- Suppose a Splay Tree is a long left-skewed chain `1 <- 2 <- 3 <- ... <- n` and you access `1`.
- Naive single rotations push `1` to root while leaving the rest as a chain of length `n - 1` (still $O(n)$ on the next access!).
- True **Zig-Zig** (rotate `g`, then rotate `p`) pairs nodes up along the spine and cuts the depth of **every** node on the path roughly in **half**, yielding $O(\log n)$ amortized cost!

---

## Implementation
- **C++ Solution:** [06-splay-tree-access-split-join.cpp](06-splay-tree-access-split-join.cpp)
