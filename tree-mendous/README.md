# Tree-mendous — DSA & LeetCode Tree Study Playbook

A C++ study collection of **22 classic Binary Tree, Traversal, BST, and Balanced Tree LeetCode problems** (8 Easy, 8 Medium, 6 Hard), modeled after [`HashbyHash / hashuh`](https://github.com/Llenoxinn/HashbyHash/tree/main/hashuh) and [`Heap-Heap-Hooray / heaps-dont-lie`](https://github.com/Llenoxinn/Heap-Heap-Hooray/tree/main/heaps-dont-lie) to build **LeetCode pattern recognition**, trace intuition, and clean standalone C++ implementations.

Every problem includes:
1. **Comprehensive Guide & Trace (`<slug>.md`):** Problem statement + examples, step-by-step thinking blueprint (how to spot the tree pattern, avoid naive $O(n^2)$ traps, choose top-down vs bottom-up DFS or BFS), dry-run traces, edge cases & pitfalls, and time/space complexity.
2. **Standalone C++ (`<slug>.cpp`):** Clean C++17 implementation with no global variables, proper memory cleanup, and runnable `main()` assertion tests that compile cleanly with `g++ -std=c++17 -Wall -Wextra`.

---

## LeetCode Tree Pattern Recognition Cheat Sheet

| Pattern | Prompt Triggers | Tree Strategy |
| :--- | :--- | :--- |
| **1. Bottom-Up Postorder DFS** | *"Height"*, *"Balanced?"*, *"Diameter"*, *"Max path sum"*, *"Min cameras"*, *"Max sum BST"* | Compute child results first; bubble a **summary/sentinel** upward while updating a global/reference answer. |
| **2. Top-Down Preorder DFS** | *"Validate BST"*, *"Invert"*, *"Path sum"*, *"Serialize"*, *"Same / Symmetric"* | Pass constraints `(lo, hi)`, remaining target, or paired pointers downward from parent to children. |
| **3. Level-Order BFS (Queue)** | *"Level by level"*, *"Right side view"*, *"Min depth"*, *"Zigzag"* | Push `root` into a `queue`; snapshot `levelSize = q.size()` at the start of each layer. |
| **4. BST Inorder Property** | *"Kth smallest"*, *"Recover swapped BST"*, *"Sorted order"* | Inorder traversal of a valid BST is strictly increasing — track `prev` or count to `k` for early exit! |
| **5. BST Directional Pruning ($O(h)$)** | *"LCA of BST"*, *"Insert/Delete in BST"*, *"Search/Floor/Ceil"* | Compare target(s) against `curr->val` to discard an entire half-tree at every step without exploring both branches. |
| **6. Divide & Conquer Construction** | *"Sorted array to BST"*, *"Build from preorder + inorder"* | Pick the root (`mid` or `preorder[idx++]`), partition left/right index ranges `[l..r]`, and recurse. |
| **7. Coordinate / Structural Encoding** | *"Vertical order"*, *"Serialize & deserialize"* | Attach `(col, row)` coordinates or `#` null sentinels so layout is preserved losslessly. |

---

## Easy Problems (8)

| # | Problem | Guide & Trace | C++ Solution | Key Pattern |
| :---: | :--- | :--- | :--- | :--- |
| 01 | Maximum Depth of Binary Tree (LC #104) | [Guide](easy/01-maximum-depth-of-binary-tree.md) | [Code](easy/01-maximum-depth-of-binary-tree.cpp) | Postorder DFS & BFS level count |
| 02 | Invert Binary Tree (LC #226) | [Guide](easy/02-invert-binary-tree.md) | [Code](easy/02-invert-binary-tree.cpp) | Top-down subtree swap |
| 03 | Balanced Binary Tree (LC #110) | [Guide](easy/03-balanced-binary-tree.md) | [Code](easy/03-balanced-binary-tree.cpp) | Bottom-up $O(n)$ height + `-1` sentinel |
| 04 | Diameter of Binary Tree (LC #543) | [Guide](easy/04-diameter-of-binary-tree.md) | [Code](easy/04-diameter-of-binary-tree.cpp) | Postorder `lh + rh` vs `1 + max(lh, rh)` |
| 05 | Convert Sorted Array to BST (LC #108) | [Guide](easy/05-sorted-array-to-bst.md) | [Code](easy/05-sorted-array-to-bst.cpp) | Midpoint divide & conquer |
| 06 | Same Tree (LC #100) | [Guide](easy/06-same-tree.md) | [Code](easy/06-same-tree.cpp) | Lockstep structural & value DFS |
| 07 | Symmetric Tree (LC #101) | [Guide](easy/07-symmetric-tree.md) | [Code](easy/07-symmetric-tree.cpp) | Mirrored outer/inner pair DFS |
| 08 | Path Sum (LC #112) | [Guide](easy/08-path-sum.md) | [Code](easy/08-path-sum.cpp) | Top-down remaining sum + leaf check |

---

## Medium Problems (8)

| # | Problem | Guide & Trace | C++ Solution | Key Pattern |
| :---: | :--- | :--- | :--- | :--- |
| 01 | Binary Tree Level Order Traversal (LC #102) | [Guide](medium/01-binary-tree-level-order-traversal.md) | [Code](medium/01-binary-tree-level-order-traversal.cpp) | Queue BFS with `levelSize` snapshot |
| 02 | Validate Binary Search Tree (LC #98) | [Guide](medium/02-validate-binary-search-tree.md) | [Code](medium/02-validate-binary-search-tree.cpp) | Top-down `(lo, hi)` range propagation |
| 03 | Kth Smallest Element in a BST (LC #230) | [Guide](medium/03-kth-smallest-element-in-a-bst.md) | [Code](medium/03-kth-smallest-element-in-a-bst.cpp) | Iterative inorder stack early-stop |
| 04 | Lowest Common Ancestor of a BST (LC #235) | [Guide](medium/04-lowest-common-ancestor-of-bst.md) | [Code](medium/04-lowest-common-ancestor-of-bst.cpp) | $O(h)$ split-point walk |
| 05 | Delete Node in a BST (LC #450) | [Guide](medium/05-delete-node-in-a-bst.md) | [Code](medium/05-delete-node-in-a-bst.cpp) | 3-case BST removal + inorder successor |
| 06 | Construct Binary Tree from Preorder & Inorder (LC #105) | [Guide](medium/06-construct-binary-tree-from-preorder-and-inorder.md) | [Code](medium/06-construct-binary-tree-from-preorder-and-inorder.cpp) | Preorder root cursor + inorder index split |
| 07 | Binary Tree Right Side View (LC #199) | [Guide](medium/07-binary-tree-right-side-view.md) | [Code](medium/07-binary-tree-right-side-view.cpp) | Level-order last node / right-first DFS |
| 08 | Lowest Common Ancestor of a Binary Tree (LC #236) | [Guide](medium/08-lowest-common-ancestor-of-binary-tree.md) | [Code](medium/08-lowest-common-ancestor-of-binary-tree.cpp) | Postorder signal bubbling |

---

## Hard Problems (6)

| # | Problem | Guide & Trace | C++ Solution | Key Pattern |
| :---: | :--- | :--- | :--- | :--- |
| 01 | Binary Tree Maximum Path Sum (LC #124) | [Guide](hard/01-binary-tree-maximum-path-sum.md) | [Code](hard/01-binary-tree-maximum-path-sum.cpp) | Postorder clamped gain + split-at-root max |
| 02 | Serialize and Deserialize Binary Tree (LC #297) | [Guide](hard/02-serialize-and-deserialize-binary-tree.md) | [Code](hard/02-serialize-and-deserialize-binary-tree.cpp) | Preorder `#` null-sentinel roundtrip |
| 03 | Recover Binary Search Tree (LC #99) | [Guide](hard/03-recover-binary-search-tree.md) | [Code](hard/03-recover-binary-search-tree.cpp) | Inorder inversion pair detection |
| 04 | Binary Tree Cameras (LC #968) | [Guide](hard/04-binary-tree-cameras.md) | [Code](hard/04-binary-tree-cameras.cpp) | Greedy bottom-up 3-state postorder DP |
| 05 | Vertical Order Traversal of a Binary Tree (LC #987) | [Guide](hard/05-vertical-order-traversal.md) | [Code](hard/05-vertical-order-traversal.cpp) | Coordinate `(col, row, val)` DFS + sort |
| 06 | Maximum Sum BST in Binary Tree (LC #1373) | [Guide](hard/06-maximum-sum-bst-in-binary-tree.md) | [Code](hard/06-maximum-sum-bst-in-binary-tree.cpp) | Bottom-up 4-tuple `(isBST, min, max, sum)` DP |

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
