# Tree-mendous — DSA & LeetCode Binary Tree & BST Playbook

A comprehensive C++ study collection of **40 classic Binary Tree and Binary Search Tree (BST) LeetCode problems** (**14 Easy, 16 Medium, 10 Hard**) plus an **8-problem Black-Box BST ADT Suite (`adt/`)**, modeled after [`HashbyHash / hashuh`](https://github.com/Llenoxinn/HashbyHash/tree/main/hashuh) and [`Heap-Heap-Hooray / heaps-dont-lie`](https://github.com/Llenoxinn/Heap-Heap-Hooray/tree/main/heaps-dont-lie).

Every problem folder inside `easy/`, `medium/`, and `hard/` contains **three self-contained files**:
1. **`<num>-<slug>.md`:** Problem statement + examples, 4-step thinking blueprint, **Binary Tree/BST Solution vs. Fastest Optimal Solution** comparison table, step-by-step dry-run trace, edge cases & pitfalls, and time/space analysis.
2. **`<num>-<slug>.cpp`:** Dual-solution standard C++17 built from scratch using an index-based `TreeArena` (no `std::set`, `std::map`, `unordered_map`, `unordered_set`, or `priority_queue`; no `const`, `static`, globals, or raw `Node*` helpers), testing both the classic tree approach and the fastest/$O(1)$-space optimal variant.
3. **`<num>-<slug>-array.cpp`:** Pure raw-array C++ (**zero STL containers** — no `vector`, `string`, `queue`, `stack`, `map`, `set`, `list`, `algorithm`), using fixed-size parallel arrays (`RawTree`, circular queues, raw stacks, and custom merge sorts/hash tables).

> **Solved Status Tracker ([`Acetylsphae`](https://leetcode.com/u/Acetylsphae/)):** Folders ending in **`-solved`** (`easy/08`, `medium/02`, `medium/03`, `medium/04`, `medium/05`) mark the **5 Binary Tree & BST problems** confirmed in `Acetylsphae`'s public `recentAcSubmissionList` (out of 8 total Tree solves reported in LeetCode `tagProblemCounts`, as `recentAcSubmissionList` returns the 20 most recent submissions).

---

## LeetCode Tree & BST Pattern Recognition Cheat Sheet

| Pattern | Prompt Triggers | Tree / BST Strategy |
| :--- | :--- | :--- |
| **1. Bottom-Up Postorder DFS & Tree DP** | *"Height"*, *"Balanced?"*, *"Diameter"*, *"Max path sum"*, *"Min cameras"*, *"Max sum BST"* | Compute child summaries first; propagate `(isBST, min, max, sum)`, height/`-1` sentinel, or 3-state camera flags upward. |
| **2. Top-Down Preorder DFS** | *"Validate BST"*, *"Invert"*, *"Path sum"*, *"Good nodes"*, *"Same / Symmetric"* | Push constraints `(lo, hi)`, running `maxSoFar`, remaining target, or paired mirror indices down to children. |
| **3. Level-Order BFS & Zigzag** | *"Level by level"*, *"Right side view"*, *"Min depth"*, *"Zigzag"* | Push `root` into queue; snapshot `levelSize` per wave and write directly to `i` or `levelSize - 1 - i`. |
| **4. BST Inorder Property & Dual Iterators** | *"Kth smallest"*, *"Min abs diff"*, *"Two Sum in BST"*, *"Recover BST"*, *"BST iterator"* | Inorder traversal visits a BST in strictly sorted ascending order — walk lazily with a left-spine stack or squeeze from both ends! |
| **5. Morris $O(1)$-Space Threading** | *"$O(1)$ space validate/kth/recover/diff/flatten"* | Temporarily thread each inorder predecessor's `right` child back to `curr`, and always unwind threads cleanly before exiting. |
| **6. BST Directional Pruning ($O(h)$)** | *"Search/Insert/Delete in BST"*, *"LCA of BST"*, *"Range sum"*, *"Merge BSTs"* | Compare key(s) against `val[curr]` to discard an entire half-tree at every step without visiting irrelevant branches. |
| **7. Stop-Boundary & Preorder Construction** | *"Sorted array to BST"*, *"Preorder+Inorder"*, *"Inorder+Postorder"*, *"Recover from dashes"*, *"Balance BST (DSW)"* | Pass ancestor `stopVal` for $O(n)$ zero-map tree construction, monotonic depth stacks for dash strings, or DSW vine-compression for $O(1)$-space rebalancing. |
| **8. Prefix Sum, Combinatorics & Euler/Two-Pass** | *"Any downward path sum"*, *"Ways to reorder BST"*, *"Subtree removal queries"* | Backtrack custom open-addressing prefix tables on trees, interleave subtree sizes with Pascal's triangle, or sweep `L->R` & `R->L` preorder max depths. |
| **9. Black-Box BST ADT Separation** | *"Decoupled consumer using only `insert`/`remove`/`getMin`/`getFloor`/`getCeil`"* | Program against [`adt/tree_adt.hpp`](adt/tree_adt.hpp) (`template <typename BST>`) and verify identically on `ArrayBST` and `BalancedAVL`. |

---

## Easy Problems (14)

| # | Problem | Status | Guide & Trace | Standard C++ | Raw-Array C++ | Key Pattern |
| :---: | :--- | :---: | :--- | :--- | :--- | :--- |
| 01 | Maximum Depth of Binary Tree (LC #104) | — | [Guide](easy/01-maximum-depth-of-binary-tree/01-maximum-depth-of-binary-tree.md) | [Code](easy/01-maximum-depth-of-binary-tree/01-maximum-depth-of-binary-tree.cpp) | [Array](easy/01-maximum-depth-of-binary-tree/01-maximum-depth-of-binary-tree-array.cpp) | Postorder DFS vs. BFS level count |
| 02 | Invert Binary Tree (LC #226) | — | [Guide](easy/02-invert-binary-tree/02-invert-binary-tree.md) | [Code](easy/02-invert-binary-tree/02-invert-binary-tree.cpp) | [Array](easy/02-invert-binary-tree/02-invert-binary-tree-array.cpp) | Preorder DFS vs. BFS subtree swap |
| 03 | Balanced Binary Tree (LC #110) | — | [Guide](easy/03-balanced-binary-tree/03-balanced-binary-tree.md) | [Code](easy/03-balanced-binary-tree/03-balanced-binary-tree.cpp) | [Array](easy/03-balanced-binary-tree/03-balanced-binary-tree-array.cpp) | Bottom-up `-1` height sentinel ($O(n)$) |
| 04 | Diameter of Binary Tree (LC #543) | — | [Guide](easy/04-diameter-of-binary-tree/04-diameter-of-binary-tree.md) | [Code](easy/04-diameter-of-binary-tree/04-diameter-of-binary-tree.cpp) | [Array](easy/04-diameter-of-binary-tree/04-diameter-of-binary-tree-array.cpp) | Postorder `lh + rh` vs. `1 + max(lh, rh)` |
| 05 | Convert Sorted Array to BST (LC #108) | — | [Guide](easy/05-sorted-array-to-bst/05-sorted-array-to-bst.md) | [Code](easy/05-sorted-array-to-bst/05-sorted-array-to-bst.cpp) | [Array](easy/05-sorted-array-to-bst/05-sorted-array-to-bst-array.cpp) | Midpoint divide & conquer / iterative stack |
| 06 | Same Tree (LC #100) | — | [Guide](easy/06-same-tree/06-same-tree.md) | [Code](easy/06-same-tree/06-same-tree.cpp) | [Array](easy/06-same-tree/06-same-tree-array.cpp) | Lockstep structural DFS & paired BFS |
| 07 | Symmetric Tree (LC #101) | — | [Guide](easy/07-symmetric-tree/07-symmetric-tree.md) | [Code](easy/07-symmetric-tree/07-symmetric-tree.cpp) | [Array](easy/07-symmetric-tree/07-symmetric-tree-array.cpp) | Mirrored outer/inner pair DFS & BFS |
| 08 | Path Sum (LC #112) | **Solved** | [Guide](easy/08-path-sum-solved/08-path-sum.md) | [Code](easy/08-path-sum-solved/08-path-sum.cpp) | [Array](easy/08-path-sum-solved/08-path-sum-array.cpp) | Remaining-sum DFS + explicit leaf check |
| 09 | Minimum Depth of Binary Tree (LC #111) | — | [Guide](easy/09-minimum-depth-of-binary-tree/09-minimum-depth-of-binary-tree.md) | [Code](easy/09-minimum-depth-of-binary-tree/09-minimum-depth-of-binary-tree.cpp) | [Array](easy/09-minimum-depth-of-binary-tree/09-minimum-depth-of-binary-tree-array.cpp) | Single-child DFS guard vs. BFS early leaf exit |
| 10 | Subtree of Another Tree (LC #572) | — | [Guide](easy/10-subtree-of-another-tree/10-subtree-of-another-tree.md) | [Code](easy/10-subtree-of-another-tree/10-subtree-of-another-tree.cpp) | [Array](easy/10-subtree-of-another-tree/10-subtree-of-another-tree-array.cpp) | Structural DFS vs. delimited preorder + KMP |
| 11 | Search in a Binary Search Tree (LC #700) | — | [Guide](easy/11-search-in-a-binary-search-tree/11-search-in-a-binary-search-tree.md) | [Code](easy/11-search-in-a-binary-search-tree/11-search-in-a-binary-search-tree.cpp) | [Array](easy/11-search-in-a-binary-search-tree/11-search-in-a-binary-search-tree-array.cpp) | $O(h)$ directional BST search ($O(1)$ space) |
| 12 | Range Sum of BST (LC #938) | — | [Guide](easy/12-range-sum-of-bst/12-range-sum-of-bst.md) | [Code](easy/12-range-sum-of-bst/12-range-sum-of-bst.cpp) | [Array](easy/12-range-sum-of-bst/12-range-sum-of-bst-array.cpp) | Pruned iterative stack BST DFS ($O(h + k)$) |
| 13 | Minimum Absolute Difference in BST (LC #530) | — | [Guide](easy/13-minimum-absolute-difference-in-bst/13-minimum-absolute-difference-in-bst.md) | [Code](easy/13-minimum-absolute-difference-in-bst/13-minimum-absolute-difference-in-bst.cpp) | [Array](easy/13-minimum-absolute-difference-in-bst/13-minimum-absolute-difference-in-bst-array.cpp) | Inorder `prev` diff vs. Morris $O(1)$ space |
| 14 | Two Sum IV - Input is a BST (LC #653) | — | [Guide](easy/14-two-sum-iv-input-is-a-bst/14-two-sum-iv-input-is-a-bst.md) | [Code](easy/14-two-sum-iv-input-is-a-bst/14-two-sum-iv-input-is-a-bst.cpp) | [Array](easy/14-two-sum-iv-input-is-a-bst/14-two-sum-iv-input-is-a-bst-array.cpp) | Dual stack BST iterators ($O(h)$ space) |

---

## Medium Problems (16)

| # | Problem | Status | Guide & Trace | Standard C++ | Raw-Array C++ | Key Pattern |
| :---: | :--- | :---: | :--- | :--- | :--- | :--- |
| 01 | Binary Tree Level Order Traversal (LC #102) | — | [Guide](medium/01-binary-tree-level-order-traversal/01-binary-tree-level-order-traversal.md) | [Code](medium/01-binary-tree-level-order-traversal/01-binary-tree-level-order-traversal.cpp) | [Array](medium/01-binary-tree-level-order-traversal/01-binary-tree-level-order-traversal-array.cpp) | Queue BFS `levelSize` vs. depth DFS |
| 02 | Validate Binary Search Tree (LC #98) | **Solved** | [Guide](medium/02-validate-binary-search-tree-solved/02-validate-binary-search-tree.md) | [Code](medium/02-validate-binary-search-tree-solved/02-validate-binary-search-tree.cpp) | [Array](medium/02-validate-binary-search-tree-solved/02-validate-binary-search-tree-array.cpp) | `(lo, hi)` bounds vs. Morris $O(1)$ inorder |
| 03 | Kth Smallest Element in a BST (LC #230) | **Solved** | [Guide](medium/03-kth-smallest-element-in-a-bst-solved/03-kth-smallest-element-in-a-bst.md) | [Code](medium/03-kth-smallest-element-in-a-bst-solved/03-kth-smallest-element-in-a-bst.cpp) | [Array](medium/03-kth-smallest-element-in-a-bst-solved/03-kth-smallest-element-in-a-bst-array.cpp) | Iterative spine stack vs. thread-safe Morris |
| 04 | Lowest Common Ancestor of a BST (LC #235) | **Solved** | [Guide](medium/04-lowest-common-ancestor-of-bst-solved/04-lowest-common-ancestor-of-bst.md) | [Code](medium/04-lowest-common-ancestor-of-bst-solved/04-lowest-common-ancestor-of-bst.cpp) | [Array](medium/04-lowest-common-ancestor-of-bst-solved/04-lowest-common-ancestor-of-bst-array.cpp) | $O(h)$ split-point walk ($O(1)$ iterative) |
| 05 | Delete Node in a BST (LC #450) | **Solved** | [Guide](medium/05-delete-node-in-a-bst-solved/05-delete-node-in-a-bst.md) | [Code](medium/05-delete-node-in-a-bst-solved/05-delete-node-in-a-bst.cpp) | [Array](medium/05-delete-node-in-a-bst-solved/05-delete-node-in-a-bst-array.cpp) | 3-case BST remove + iterative parent tracking |
| 06 | Construct Binary Tree from Preorder & Inorder (LC #105) | — | [Guide](medium/06-construct-binary-tree-from-preorder-and-inorder/06-construct-binary-tree-from-preorder-and-inorder.md) | [Code](medium/06-construct-binary-tree-from-preorder-and-inorder/06-construct-binary-tree-from-preorder-and-inorder.cpp) | [Array](medium/06-construct-binary-tree-from-preorder-and-inorder/06-construct-binary-tree-from-preorder-and-inorder-array.cpp) | Stop-boundary $O(n)$ DFS (zero hash map!) |
| 07 | Binary Tree Right Side View (LC #199) | — | [Guide](medium/07-binary-tree-right-side-view/07-binary-tree-right-side-view.md) | [Code](medium/07-binary-tree-right-side-view/07-binary-tree-right-side-view.cpp) | [Array](medium/07-binary-tree-right-side-view/07-binary-tree-right-side-view-array.cpp) | BFS last node vs. right-first DFS ($O(h)$) |
| 08 | Lowest Common Ancestor of a Binary Tree (LC #236) | — | [Guide](medium/08-lowest-common-ancestor-of-binary-tree/08-lowest-common-ancestor-of-binary-tree.md) | [Code](medium/08-lowest-common-ancestor-of-binary-tree/08-lowest-common-ancestor-of-binary-tree.cpp) | [Array](medium/08-lowest-common-ancestor-of-binary-tree/08-lowest-common-ancestor-of-binary-tree-array.cpp) | Path prefix vs. postorder signal bubbling |
| 09 | Binary Tree Zigzag Level Order Traversal (LC #103) | — | [Guide](medium/09-binary-tree-zigzag-level-order-traversal/09-binary-tree-zigzag-level-order-traversal.md) | [Code](medium/09-binary-tree-zigzag-level-order-traversal/09-binary-tree-zigzag-level-order-traversal.cpp) | [Array](medium/09-binary-tree-zigzag-level-order-traversal/09-binary-tree-zigzag-level-order-traversal-array.cpp) | BFS direct index placement (`levelSize - 1 - i`) |
| 10 | Insert into a Binary Search Tree (LC #701) | — | [Guide](medium/10-insert-into-a-binary-search-tree/10-insert-into-a-binary-search-tree.md) | [Code](medium/10-insert-into-a-binary-search-tree/10-insert-into-a-binary-search-tree.cpp) | [Array](medium/10-insert-into-a-binary-search-tree/10-insert-into-a-binary-search-tree-array.cpp) | $O(h)$ directional BST insert ($O(1)$ space) |
| 11 | Count Good Nodes in Binary Tree (LC #1448) | — | [Guide](medium/11-count-good-nodes-in-binary-tree/11-count-good-nodes-in-binary-tree.md) | [Code](medium/11-count-good-nodes-in-binary-tree/11-count-good-nodes-in-binary-tree.cpp) | [Array](medium/11-count-good-nodes-in-binary-tree/11-count-good-nodes-in-binary-tree-array.cpp) | Top-down `maxSoFar` DFS & explicit stack |
| 12 | Flatten Binary Tree to Linked List (LC #114) | — | [Guide](medium/12-flatten-binary-tree-to-linked-list/12-flatten-binary-tree-to-linked-list.md) | [Code](medium/12-flatten-binary-tree-to-linked-list/12-flatten-binary-tree-to-linked-list.cpp) | [Array](medium/12-flatten-binary-tree-to-linked-list/12-flatten-binary-tree-to-linked-list-array.cpp) | Reverse postorder vs. Morris $O(1)$ rewiring |
| 13 | Binary Search Tree Iterator (LC #173) | — | [Guide](medium/13-binary-search-tree-iterator/13-binary-search-tree-iterator.md) | [Code](medium/13-binary-search-tree-iterator/13-binary-search-tree-iterator.cpp) | [Array](medium/13-binary-search-tree-iterator/13-binary-search-tree-iterator-array.cpp) | Lazy left-spine stack ($O(1)$ amortized) |
| 14 | Construct Binary Tree from Inorder & Postorder (LC #106) | — | [Guide](medium/14-construct-binary-tree-from-inorder-and-postorder/14-construct-binary-tree-from-inorder-and-postorder.md) | [Code](medium/14-construct-binary-tree-from-inorder-and-postorder/14-construct-binary-tree-from-inorder-and-postorder.cpp) | [Array](medium/14-construct-binary-tree-from-inorder-and-postorder/14-construct-binary-tree-from-inorder-and-postorder-array.cpp) | Reverse stop-boundary $O(n)$ DFS (right-first!) |
| 15 | Path Sum III (LC #437) | — | [Guide](medium/15-path-sum-iii/15-path-sum-iii.md) | [Code](medium/15-path-sum-iii/15-path-sum-iii.cpp) | [Array](medium/15-path-sum-iii/15-path-sum-iii-array.cpp) | Prefix sum backtracking + custom hash table |
| 16 | Balance a Binary Search Tree (LC #1382) | — | [Guide](medium/16-balance-a-binary-search-tree/16-balance-a-binary-search-tree.md) | [Code](medium/16-balance-a-binary-search-tree/16-balance-a-binary-search-tree.cpp) | [Array](medium/16-balance-a-binary-search-tree/16-balance-a-binary-search-tree-array.cpp) | Inorder rebuild vs. DSW $O(1)$-space compression |

---

## Hard Problems (10)

| # | Problem | Status | Guide & Trace | Standard C++ | Raw-Array C++ | Key Pattern |
| :---: | :--- | :---: | :--- | :--- | :--- | :--- |
| 01 | Binary Tree Maximum Path Sum (LC #124) | — | [Guide](hard/01-binary-tree-maximum-path-sum/01-binary-tree-maximum-path-sum.md) | [Code](hard/01-binary-tree-maximum-path-sum/01-binary-tree-maximum-path-sum.cpp) | [Array](hard/01-binary-tree-maximum-path-sum/01-binary-tree-maximum-path-sum-array.cpp) | Clamped postorder gain + split-at-root max |
| 02 | Serialize and Deserialize Binary Tree (LC #297) | — | [Guide](hard/02-serialize-and-deserialize-binary-tree/02-serialize-and-deserialize-binary-tree.md) | [Code](hard/02-serialize-and-deserialize-binary-tree/02-serialize-and-deserialize-binary-tree.cpp) | [Array](hard/02-serialize-and-deserialize-binary-tree/02-serialize-and-deserialize-binary-tree-array.cpp) | Preorder `#` sentinel & BFS codec |
| 03 | Recover Binary Search Tree (LC #99) | — | [Guide](hard/03-recover-binary-search-tree/03-recover-binary-search-tree.md) | [Code](hard/03-recover-binary-search-tree/03-recover-binary-search-tree.cpp) | [Array](hard/03-recover-binary-search-tree/03-recover-binary-search-tree-array.cpp) | Inorder inversion pairs vs. Morris $O(1)$ recovery |
| 04 | Binary Tree Cameras (LC #968) | — | [Guide](hard/04-binary-tree-cameras/04-binary-tree-cameras.md) | [Code](hard/04-binary-tree-cameras/04-binary-tree-cameras.cpp) | [Array](hard/04-binary-tree-cameras/04-binary-tree-cameras-array.cpp) | 3-state tree DP vs. greedy postorder (`0/1/2`) |
| 05 | Vertical Order Traversal of a Binary Tree (LC #987) | — | [Guide](hard/05-vertical-order-traversal/05-vertical-order-traversal.md) | [Code](hard/05-vertical-order-traversal/05-vertical-order-traversal.cpp) | [Array](hard/05-vertical-order-traversal/05-vertical-order-traversal-array.cpp) | Coordinate `(col, row, val)` merge sort / BFS |
| 06 | Maximum Sum BST in Binary Tree (LC #1373) | — | [Guide](hard/06-maximum-sum-bst-in-binary-tree/06-maximum-sum-bst-in-binary-tree.md) | [Code](hard/06-maximum-sum-bst-in-binary-tree/06-maximum-sum-bst-in-binary-tree.cpp) | [Array](hard/06-maximum-sum-bst-in-binary-tree/06-maximum-sum-bst-in-binary-tree-array.cpp) | Bottom-up 4-tuple `(isBST, min, max, sum)` DP |
| 07 | Recover a Tree From Preorder Traversal (LC #1028) | — | [Guide](hard/07-recover-a-tree-from-preorder-traversal/07-recover-a-tree-from-preorder-traversal.md) | [Code](hard/07-recover-a-tree-from-preorder-traversal/07-recover-a-tree-from-preorder-traversal.cpp) | [Array](hard/07-recover-a-tree-from-preorder-traversal/07-recover-a-tree-from-preorder-traversal-array.cpp) | Depth-lookahead DFS & monotonic depth stack |
| 08 | Number of Ways to Reorder Array to Get Same BST (LC #1569) | — | [Guide](hard/08-number-of-ways-to-reorder-array-to-get-same-bst/08-number-of-ways-to-reorder-array-to-get-same-bst.md) | [Code](hard/08-number-of-ways-to-reorder-array-to-get-same-bst/08-number-of-ways-to-reorder-array-to-get-same-bst.cpp) | [Array](hard/08-number-of-ways-to-reorder-array-to-get-same-bst/08-number-of-ways-to-reorder-array-to-get-same-bst-array.cpp) | Subtree-size Pascal combinatorics DP |
| 09 | Height After Subtree Removal Queries (LC #2458) | — | [Guide](hard/09-height-of-binary-tree-after-subtree-removal-queries/09-height-of-binary-tree-after-subtree-removal-queries.md) | [Code](hard/09-height-of-binary-tree-after-subtree-removal-queries/09-height-of-binary-tree-after-subtree-removal-queries.cpp) | [Array](hard/09-height-of-binary-tree-after-subtree-removal-queries/09-height-of-binary-tree-after-subtree-removal-queries-array.cpp) | Euler prefix/suffix max vs. two-pass L/R sweep |
| 10 | Merge BSTs to Create Single BST (LC #1932) | — | [Guide](hard/10-merge-bsts-to-create-single-bst/10-merge-bsts-to-create-single-bst.md) | [Code](hard/10-merge-bsts-to-create-single-bst/10-merge-bsts-to-create-single-bst.cpp) | [Array](hard/10-merge-bsts-to-create-single-bst/10-merge-bsts-to-create-single-bst-array.cpp) | Root-degree check + custom hash `(lo, hi)` merge |

---

## Black-Box BST ADT Suite (`adt/`)

Decoupled consumer templates (`template <typename BST>`) solving **8 Easy, Medium, and Hard LeetCode problems** strictly through the shared public BST ADT interface in [`adt/tree_adt.hpp`](adt/tree_adt.hpp), tested identically on both **`ArrayBST`** (fixed parallel arrays) and **`BalancedAVL`** (self-balancing AVL index pool):

- **Full ADT Contract & Problem Index:** [`adt/README.md`](adt/README.md)
- **Shared Swappable Header (`ArrayBST` vs. `BalancedAVL`):** [`adt/tree_adt.hpp`](adt/tree_adt.hpp)

---

## Compiling & Running Any Problem

All `.cpp` files compile cleanly with strict warnings as errors (`-Wall -Wextra -Werror`):

```powershell
g++ -std=c++17 -Wall -Wextra -Werror tree-mendous/medium/06-construct-binary-tree-from-preorder-and-inorder/06-construct-binary-tree-from-preorder-and-inorder.cpp -o test.exe
.\test.exe
```

Run any raw-array or ADT consumer the exact same way:

```powershell
g++ -std=c++17 -Wall -Wextra -Werror tree-mendous/medium/16-balance-a-binary-search-tree/16-balance-a-binary-search-tree-array.cpp -o test_arr.exe
.\test_arr.exe

g++ -std=c++17 -Wall -Wextra -Werror tree-mendous/adt/07-contains-duplicate-iii/07-contains-duplicate-iii.cpp -o test_adt.exe
.\test_adt.exe
```

---

## Companion Resources

- **Repository Root:** [`Leaf-It-To-Me`](../README.md) · [`treeNotes.md`](../treeNotes.md)
- **Exam Prep Hub:** [`cmsc123/`](../cmsc123/README.md)
- **Sibling Playbooks:** [`HashbyHash / hashuh`](https://github.com/Llenoxinn/HashbyHash/tree/main/hashuh) · [`Heap-Heap-Hooray / heaps-dont-lie`](https://github.com/Llenoxinn/Heap-Heap-Hooray/tree/main/heaps-dont-lie)
