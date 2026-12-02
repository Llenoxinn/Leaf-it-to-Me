# 02. Serialize and Deserialize Binary Tree (LeetCode #297)

- **Difficulty:** Hard
- **Pattern:** Preorder `#` Null-Sentinel Codec / Iterative Level-Order BFS Codec
- **Reference:** [LeetCode 297 — Serialize and Deserialize Binary Tree](https://leetcode.com/problems/serialize-and-deserialize-binary-tree/)

---

## Problem Statement

Design an algorithm to **serialize** a binary tree into a string and **deserialize** that string back into the exact structurally identical binary tree.

### Example

```text
        1
       / \
      2   3
         / \
        4   5

Preorder Codec: "1,2,#,#,3,4,#,#,5,#,#"
BFS Codec:      "1,2,3,#,#,4,5,#,#,#,#"
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
A single traversal **without** null markers loses tree shape (`[1, 2]` vs `[1, null, 2]` both have preorder `1,2`). Including explicit `#` sentinels for every null child preserves structure **losslessly** in a single stream $\rightarrow$ **Preorder `#` DFS Codec** or **Level-Order BFS Codec**.

### 2. Brute Force Bottleneck
Encoding both Preorder and Inorder breaks whenever duplicate node values exist (LC #297 allows duplicates!). Explicit `#` sentinels handle arbitrary duplicate and negative node values cleanly in $O(n)$ time.

### 3. Data Structure Design
Inside `TreeArena`:
- **Preorder Codec:** Serializes `val[u]`, then `left[u]`, then `right[u]`, writing `#` on `-1`. Deserialization reads tokens with a shared `int &pos` cursor.
- **BFS Codec:** Uses a queue storing node indices (including `-1` placeholders during serialization), then rebuilds nodes pairwise `(left, right)` per dequeued parent during deserialization.

### 4. Algorithm Blueprint
- **Preorder Serialize:** Emit `#` if `u == -1`; else emit `val[u]`, recurse left, recurse right.
- **Preorder Deserialize:** Read next token; if `#`, return `-1`; else allocate `u = t.newNode(v)`, assign `t.left[u] = decode(...)`, `t.right[u] = decode(...)`.
- **BFS Serialize/Deserialize:** Enqueue `root`; dequeue `u`, emit `val[u]` and push both children (`-1` included) if `u != -1`, else emit `#`. To decode, allocate root from token `0`, push onto queue, and pop parents pairing next two tokens as `left` and `right`.

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Preorder `#` DFS Codec** | $O(n)$ | $O(n)$ stream + $O(h)$ stack | Explicit `#` markers preserve shape recursively | Very compact code; stack grows to $O(n)$ on skewed trees |
| **Iterative Level-Order BFS Codec** | $O(n)$ | $O(n)$ stream + $O(w)$ queue | Emit `#` per child in level order | Immune to recursion stack overflow; matches LeetCode's visual tree notation |

---

## Step-by-Step Dry-Run Trace (`1(2, 3(4, 5))` via Preorder Codec)

| Token Cursor | Token | Created Node | Next Expected |
| :---: | :---: | :--- | :--- |
| `0` | `1` | Node `1` | `1.left`, `1.right` |
| `1` | `2` | Node `2` | `2.left`, `2.right` |
| `2`, `3` | `#`, `#` | `-1`, `-1` | Return to `1.right` |
| `4` | `3` | Node `3` | `3.left`, `3.right` |
| `5..10` | `4,#,#,5,#,#` | Nodes `4`, `5` | Complete tree `1(2,3(4,5))` |

---

## Edge Cases & Common Pitfalls

1. **Duplicate node values & negative numbers:** Delimiting tokens by commas `,` handles `-1000` cleanly without confusing `-` with null (`#`).
2. **Empty tree (`root == -1`):** Serializes to `"#"` (Preorder) or `""` / `"#"` (BFS) and decodes back to `-1`.
3. **Avoid `sstream` bloat in raw-array mode:** Parse signed integers manually character-by-character from `char buf[]`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [02-serialize-and-deserialize-binary-tree.cpp](02-serialize-and-deserialize-binary-tree.cpp) — tests both Preorder DFS Codec and Level-Order BFS Codec on complex, duplicate-value, negative, and empty trees.
- **Pure Raw-Array C++ (Zero STL):** [02-serialize-and-deserialize-binary-tree-array.cpp](02-serialize-and-deserialize-binary-tree-array.cpp) — serializes directly into `char buf[MAX_BUF]` with manual `appendInt`/`parseToken` (no `<string>`, no `<sstream>`, no `<vector>`).

---

## Time & Space Complexity

- **Time Complexity:** $O(n)$ for both serialize and deserialize.
- **Space Complexity:** $O(n)$ output string + $O(h)$ DFS stack / $O(w)$ BFS queue.
