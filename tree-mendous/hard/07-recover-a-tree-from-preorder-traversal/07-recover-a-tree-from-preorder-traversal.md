# 07. Recover a Tree From Preorder Traversal (LeetCode #1028)

- **Difficulty:** Hard
- **Pattern:** Depth-Lookahead Recursive Parser / Iterative Monotonic Depth Stack
- **Reference:** [LeetCode 1028 — Recover a Tree From Preorder Traversal](https://leetcode.com/problems/recover-a-tree-from-preorder-traversal/)

---

## Problem Statement

We run a **preorder** depth-first search on a binary tree root. At each node in this traversal, we output `D` dashes (where `D` is the **depth** of this node, with root at depth `0`), then output the integer value of this node. If a node has only **one** child, that child is guaranteed to be the **left** child. Given the serialized string `traversal`, recover the tree and return its root.

### Examples

```text
Example 1:
Input:  traversal = "1-2--3--4-5--6--7"
Output:       1
            /   \
           2     5
          / \   / \
         3   4 6   7

Example 2:
Input:  traversal = "1-2--3---4-5--6---7"
Output: 1 -> left(2 -> left(3 -> left(4))), right(5 -> left(6 -> left(7)))

Example 3:
Input:  traversal = "1-401--349---90--88"
Output: 1 -> left(401 -> left(349 -> left(90)), right(88))
```

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
A preorder stream prefixed by dash counts encodes exact **`(depth, value)`** tokens! Every node attaches to the most recent ancestor at `depth - 1`, filling `left` first before `right` $\rightarrow$ **Monotonic Depth Stack** or **Lookahead Depth-Matching DFS**.

### 2. Brute Force Bottleneck
Splitting the entire string into a token array of `(depth, val)` pairs first allocates $O(n)$ extra token structs before constructing the tree. Streaming directly over the string with `pos` uses only $O(h)$ auxiliary stack space!

### 3. Data Structure Design
Inside `TreeArena`:
- **Recursive Lookahead DFS:** Counts `dashes` starting at `pos` **without advancing `pos`** until `dashes == expectedDepth`. Only when depth matches does it consume the dashes and digits, allocate node `u`, and recursively parse `left[u]` then `right[u]` at `depth + 1`.
- **Iterative Monotonic Depth Stack:** Keeps the current ancestor chain on `stack<int>` so `st.size()` **literally equals the depth of the next child to attach**! Pop while `(int)st.size() > depth`, attach new node to `left[st.top()]` if `-1` else `right[st.top()]`, and push the new node.

### 4. Algorithm Blueprint (Iterative Depth Stack)
1. Parse `(depth, val)` sequentially using index `i`.
2. Allocate `node = t.newNode(val)`.
3. Pop from `st` until `(int)st.size() == depth`.
4. If `!st.empty()`:
   - `int p = st.top();`
   - If `t.left[p] == -1`, `t.left[p] = node;` else `t.right[p] = node;`.
5. Push `node` onto `st`. (Root is the bottommost element pushed when `depth == 0`.)

---

## Binary Tree Solution vs. Fastest Optimal Solution

| Approach | Time | Space | Key Mechanism | Trade-off |
| :--- | :---: | :---: | :--- | :--- |
| **Recursive Depth-Lookahead Parser** | $O(L)$ | $O(h)$ call stack | Peek dashes; advance `pos` only on `dashes == depth` | Clean recursion; stack depth up to $n$ on skewed chains |
| **Iterative Monotonic Depth Stack** | **$O(L)$** | **$O(h)$** explicit stack | `while (st.size() > depth) st.pop()` | Single left-to-right pass; immune to recursion overflow |

*(Here $L$ is the string length; every character is inspected at most a constant number of times.)*

---

## Step-by-Step Dry-Run Trace (`"1-401--349---90--88"`)

| Parsed `(depth, val)` | Stack Pop Until Size == `depth` | Attached To | Stack After |
| :---: | :--- | :--- | :--- |
| `(0, 1)` | size `0` | Root = `1` | `[1]` |
| `(1, 401)` | size `1 == 1` | `left[1] = 401` | `[1, 401]` |
| `(2, 349)` | size `2 == 2` | `left[401] = 349` | `[1, 401, 349]` |
| `(3, 90)` | size `3 == 3` | `left[349] = 90` | `[1, 401, 349, 90]` |
| `(2, 88)` | Pop `90`, `349` -> size `2` | **`right[401] = 88`** | `[1, 401, 88]` |

---

## Edge Cases & Common Pitfalls

1. **Multi-digit values (`401`, `10^9`):** Parse full integer loop `while (pos < len && isDigit)`, not single character!
2. **Consuming dashes before checking depth in recursion:** If `dashes != expectedDepth`, **do NOT advance `pos`**, otherwise the caller parent loses the dashes needed to match its own level!
3. **Mutable `char[]` buffers in raw-array mode:** Store test strings in `char s[] = "...";` so `-Werror=write-strings` stays satisfied without `const`.

---

## Implementation Comparison

- **Standard C++ (Dual Index-Arena Solutions):** [07-recover-a-tree-from-preorder-traversal.cpp](07-recover-a-tree-from-preorder-traversal.cpp) — tests both `recoverPreorderRecursive` and `recoverPreorderStack` on multi-branch, multi-digit, and deep single-child cases.
- **Pure Raw-Array C++ (Zero STL):** [07-recover-a-tree-from-preorder-traversal-array.cpp](07-recover-a-tree-from-preorder-traversal-array.cpp) — runs both parsers directly over `char[]` and `RawTree`.

---

## Time & Space Complexity

- **Time Complexity:** $O(L)$ where $L$ is the input string length (each character scanned at most twice in recursive lookahead, strictly once in stack).
- **Space Complexity:** $O(h)$ auxiliary stack space.
