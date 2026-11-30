# Tree-mendous — DSA & LeetCode Tree Study Playbook

A C++ study collection of **15 classic Binary Tree, Traversal, BST, and Balanced Tree LeetCode problems** (5 Easy, 6 Medium, 4 Hard), modeled after [`HashbyHash / hashuh`](https://github.com/Llenoxinn/HashbyHash/tree/main/hashuh) and [`Heap-Heap-Hooray / heaps-dont-lie`](https://github.com/Llenoxinn/Heap-Heap-Hooray/tree/main/heaps-dont-lie) to build **LeetCode pattern recognition**, trace intuition, and clean standalone C++ implementations.

Every problem includes:
1. **Comprehensive Guide & Trace (`<slug>.md`):** Problem statement + examples, step-by-step thinking blueprint (how to recognize the tree pattern, avoid naive $O(n^2)$ traps, choose top-down vs bottom-up DFS or BFS), dry-run traces, edge cases & pitfalls, and time/space complexity.
2. **Standalone C++ (`<slug>.cpp`):** Clean C++17 implementation with no global variables, proper memory cleanup, and runnable `main()` assertion tests that compile cleanly with `g++ -std=c++17 -Wall -Wextra`.

---

## LeetCode Tree Pattern Recognition Cheat Sheet

| Pattern | Prompt Triggers | Tree Strategy |
| :--- | :--- | :--- |
| **1. Bottom-Up Postorder DFS** | *"Height"*, *"Balanced?"*, *"Diameter"*, *"Max path sum"*, *"Min cameras"* | Compute child results first; return a **single upward value** to parent while updating a **global/reference answer** (or returning `-1` on violation). |
| **2. Top-Down Preorder DFS** | *"Validate BST"*, *"Invert"*, *"Serialize"*, *"Path bounds"* | Pass constraints `(minBound, maxBound)` or state downward from parent to children before recursing. |
| **3. Level-Order BFS (Queue)** | *"Level by level"*, *"Right side view"*, *"Min depth"*, *"Zigzag"* | Push `root` into a `queue`; snapshot `levelSize = q.size()` at the start of each layer. |
| **4. BST Inorder Property** | *"Kth smallest"*, *"Recover swapped BST"*, *"Sorted order"* | Inorder traversal of a valid BST is strictly increasing — track `prev` or count to `k` for early exit! |
| **5. BST Directional Pruning ($O(h)$)** | *"LCA of BST"*, *"Insert/Delete in BST"*, *"Search/Floor/Ceil"* | Compare target(s) against `curr->val` to discard an entire half-tree at every step without exploring both branches. |
| **6. Divide & Conquer Construction** | *"Sorted array to BST"*, *"Build from preorder + inorder"* | Pick the root (`mid` or `preorder[idx++]`), partition left/right index ranges `[l..r]`, and recurse. |

---

## Easy Problems (5)

| # | Problem | Guide & Trace | C++ Solution | Key Pattern |
| :---: | :--- | :--- | :--- | :--- |
| 01 | Maximum Depth of Binary Tree (LC #104) | [Guide](easy/01-maximum-depth-of-binary-tree.md) | [Code](easy/01-maximum-depth-of-binary-tree.cpp) | Postorder DFS & BFS level count |
| 02 | Invert Binary Tree (LC #226) | [Guide](easy/02-invert-binary-tree.md) | [Code](easy/02-invert-binary-tree.cpp) | Top-down subtree swap |
| 03 | Balanced Binary Tree (LC #110) | [Guide](easy/03-balanced-binary-tree.md) | [Code](easy/03-balanced-binary-tree.cpp) | Bottom-up $O(n)$ height + `-1` sentinel |
| 04 | Diameter of Binary Tree (LC #543) | [Guide](easy/04-diameter-of-binary-tree.md) | [Code](easy/04-diameter-of-binary-tree.cpp) | Postorder `lh + rh` vs `1 + max(lh, rh)` |
| 05 | Convert Sorted Array to BST (LC #108) | [Guide](easy/05-sorted-array-to-bst.md) | [Code](easy/05-sorted-array-to-bst.cpp) | Midpoint divide & conquer |

---

## Medium Problems (6)

| # | Problem | Guide & Trace | C++ Solution | Key Pattern |
| :---: | :--- | :--- | :--- | :--- |
| 01 | Binary Tree Level Order Traversal (LC #102) | [Guide](medium/01-binary-tree-level-order-traversal.md) | [Code](medium/01-binary-tree-level-order-traversal.cpp) | Queue BFS with `levelSize` snapshot |
| 02 | Validate Binary Search Tree (LC #98) | [Guide](medium/02-validate-binary-search-tree.md) | [Code](medium/02-validate-binary-search-tree.cpp) | Top-down `(lo, hi)` range propagation |
| 03 | Kth Smallest Element in a BST (LC #230) | [Guide](medium/03-kth-smallest-element-in-a-bst.md) | [Code](medium/03-kth-smallest-element-in-a-bst.cpp) | Iterative inorder stack early-stop |
| 04 | Lowest Common Ancestor of a BST (LC #235) | [Guide](medium/04-lowest-common-ancestor-of-bst.md) | [Code](medium/04-lowest-common-ancestor-of-bst.cpp) | $O(h)$ split-point walk |
| 05 | Delete Node in a BST (LC #450) | [Guide](medium/05-delete-node-in-a-bst.md) | [Code](medium/05-delete-node-in-a-bst.cpp) | 3-case BST removal + inorder successor |
| 06 | Construct Binary Tree from Preorder & Inorder (LC #105) | [Guide](medium/06-construct-binary-tree-from-preorder-and-inorder.md) | [Code](medium/06-construct-binary-tree-from-preorder-and-inorder.cpp) | Preorder root cursor + inorder index split |

---

## Hard Problems (4)

| # | Problem | Guide & Trace | C++ Solution | Key Pattern |
| :---: | :--- | :--- | :--- | :--- |
| 01 | Binary Tree Maximum Path Sum (LC #124) | [Guide](hard/01-binary-tree-maximum-path-sum.md) | [Code](hard/01-binary-tree-maximum-path-sum.cpp) | Postorder clamped gain + split-at-root max |
| 02 | Serialize and Deserialize Binary Tree (LC #297) | [Guide](hard/02-serialize-and-deserialize-binary-tree.md) | [Code](hard/02-serialize-and-deserialize-binary-tree.cpp) | Preorder `#` null-sentinel roundtrip |
| 03 | Recover Binary Search Tree (LC #99) | [Guide](hard/03-recover-binary-search-tree.md) | [Code](hard/03-recover-binary-search-tree.cpp) | Inorder inversion pair detection |
| 04 | Binary Tree Cameras (LC #968) | [Guide](hard/04-binary-tree-cameras.md) | [Code](hard/04-binary-tree-cameras.cpp) | Greedy bottom-up 3-state postorder DP |

---

## Compiling & Running Any Problem

```powershell
g++ -std=c++17 -Wall -Wextra tree-mendous/easy/01-maximum-depth-of-binary-tree.cpp -o test.exe
.\test.exe
```

---

## Companion Resources

- **Repository Root:** [`Leaf-It-To-Me`](../README.md) · [`treeNotes.md`](../treeNotes.md)
- **Exam Prep Hub:** [`cmsc123/`](../cmsc123/README.md)
- **Sibling Playbooks:** [`HashbyHash / hashuh`](https://github.com/Llenoxinn/HashbyHash/tree/main/hashuh) · [`Heap-Heap-Hooray / heaps-dont-lie`](https://github.com/Llenoxinn/Heap-Heap-Hooray/tree/main/heaps-dont-lie)
