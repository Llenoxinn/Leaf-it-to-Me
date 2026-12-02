# 05. Vertical Order Traversal of a Binary Tree (LeetCode #987)

- **Difficulty:** Hard
- **Pattern:** Coordinate Encoding `(col, row, val)` + Custom Sort / Min-Max Column BFS Bucketing
- **Reference:** [LeetCode 987 — Vertical Order Traversal of a Binary Tree](https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/)

---

## Problem Statement

Given the `root` of a binary tree, calculate its **vertical order traversal**:
- Root starts at `(row = 0, col = 0)`.
- Left child is `(row + 1, col - 1)`; right child is `(row + 1, col + 1)`.
- Group values by `col` from smallest to largest; within each column, sort by `row` ascending; if two nodes share `(col, row)`, sort by **`val` ascending**.

### Examples

```text
          1 (0,0)
        /         \
    2 (1,-1)     3 (1,+1)
    /     \      /     \
4 (2,-2) 6 (2,0) 5 (2,0) 7 (2,+2)

Output: [[4], [2], [1, 5, 6], [3], [7]]
Notice nodes 6 and 5 share (row=2, col=0) -> sorted by value -> [5, 6]!
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
Vertical columns require attaching explicit 2D coordinates `(col, row)` to every node, and same-cell ties require sorting by `val`.

### 2. Brute Force Bottleneck
Normally people reach for `map<int, map<int, multiset<int>>>`, which allocates nested red-black tree nodes per cell (and violates our zero-`std::map`/zero-`std::set` rule!). Instead, flattening `(col, row, val)` triples and sorting with a single custom merge sort (or BFS-bucketing into contiguous `col` slices) is simpler, cache-friendly, and free of associative containers!

### 3. Data Structure Design
Inside `TreeArena`:
- **Approach 1 (DFS Coordinate Collection + Merge Sort):** Collects `Entry { col, row, val }` in $O(n)$ and runs a custom merge sort (`col` $\to$ `row` $\to$ `val`), then slices by `col`.
- **Approach 2 (BFS Min/Max-Col Bucketed Sort):** Runs BFS to discover `[minCol, maxCol]` naturally in increasing `row` order! Because nodes enter each column bucket `col - minCol` already ordered by `row`, we only sort same-`row` ties (`(row, val)`) inside each smaller column bucket!

### 4. Algorithm Blueprint
1. Traverse the tree tracking `(u, row, col)`.
2. **DFS Sort:** Sort all `n` entries by `(col, row, val)` and split whenever `entries[i].col != entries[i - 1].col`.
3. **BFS Bucketed:** Collect `(row, val)` in `buckets[col - minCol]`, sort only same-`row` segments (or each small column bucket by `(row, val)`), and output columns `0 .. (maxCol - minCol)`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **DFS `(col, row, val)` + Merge Sort** | $O(n \log n)$ | $O(n)$ | Flatten all triples and sort globally | Minimal logic; avoids `map`/`set` completely |
| **BFS Min/Max-Col Bucketed Sort** | $O(n + \sum k_c \log k_c)$ | $O(n)$ | BFS guarantees `row` order; sort only within columns | Faster when columns are narrow ($k_c \ll n$); avoids global column sorting |

---

## Step-by-Step Dry-Run Trace (`1(2(4,6), 3(5,7))`)

| Collected `(col, row, val)` | Sorted Order | Grouped Columns |
| :--- | :--- | :--- |
| `(0,0,1)`, `(-1,1,2)`, `(-2,2,4)`, `(0,2,6)`, `(1,1,3)`, `(0,2,5)`, `(2,2,7)` | `(-2,2,4)`, `(-1,1,2)`, `(0,0,1)`, **`(0,2,5)`**, **`(0,2,6)`**, `(1,1,3)`, `(2,2,7)` | `[[4], [2], [1, 5, 6], [3], [7]]` |

---

## Edge Cases & Common Pitfalls

1. **Same `(row, col)` tie-break:** Must sort by **node value**, NOT left-before-right DFS arrival order (`5` comes before `6` even though `6` was visited first!).
2. **Negative columns:** In BFS bucketing, compute `offset = -minCol` (or store column indices shifted after finding `minCol` / `maxCol`).
3. **Empty tree:** Returns `[]`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [05-vertical-order-traversal.cpp](05-vertical-order-traversal.cpp) — tests both `verticalTraversalDFSSort` and `verticalTraversalBFSBuckets` (zero `map`/`set`!).
- **Pure Raw-Array C++ (Zero STL):** [05-vertical-order-traversal-array.cpp](05-vertical-order-traversal-array.cpp) — uses `RawTree`, raw circular BFS queue, and an in-place merge sort on `Entry[]`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n \log n)$ worst-case for global DFS sort; $O(n \log(n / C))$ or $O(n)$ average for BFS column buckets.
- **Space Complexity:** $O(n)$ for coordinate entries and merge buffer.
