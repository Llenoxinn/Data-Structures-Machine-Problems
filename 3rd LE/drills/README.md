# Standalone C++17 Exam Drills (`3rd LE/drills/`)

Ten self-contained C++17 practice drills extending the core `3rd LE` textbook with advanced iterative, randomized, and industrial-grade variants. Every file compiles with zero warnings under `-std=c++17 -Wall -Wextra -Werror` and verifies itself via `assert` checks in `main()`.

| # | Drill | Topic | Key Technique |
| :---: | :--- | :--- | :--- |
| 01 | [`01-tree-traversals-iter.cpp`](01-tree-traversals-iter.cpp) | Binary Trees | Iterative pre/in/postorder with explicit `stack` (zero recursion) |
| 02 | [`02-bst-morris-inorder.cpp`](02-bst-morris-inorder.cpp) | BST | $O(1)$-space Morris threaded inorder traversal (restoring pointers cleanly) |
| 03 | [`03-bst-lca-and-distance.cpp`](03-bst-lca-and-distance.cpp) | BST | $O(h)$ iterative BST LCA and exact edge distance between two keys |
| 04 | [`04-avl-range-count.cpp`](04-avl-range-count.cpp) | AVL | Parent-linked AVL insertion + subtree-pruned `countRange(lo, hi)` |
| 05 | [`05-splay-locality.cpp`](05-splay-locality.cpp) | Splay Tree | Temporal-locality simulation verifying hot-key root promotion |
| 06 | [`06-heap-d-ary-minheap.cpp`](06-heap-d-ary-minheap.cpp) | Heaps | Generalized $d$-ary Min-Heap (`(i-1)/d`, `d*i + k`) |
| 07 | [`07-heap-huffman-cost.cpp`](07-heap-huffman-cost.cpp) | Heaps | Optimal Huffman prefix-code weighted path length via custom Min-Heap |
| 08 | [`08-hash-robin-hood.cpp`](08-hash-robin-hood.cpp) | Hashing | Robin Hood open addressing capping probe-sequence variance |
| 09 | [`09-hash-cuckoo.cpp`](09-hash-cuckoo.cpp) | Hashing | Two-table Cuckoo Hashing with $O(1)$ worst-case lookup |
| 10 | [`10-hash-bloom-filter.cpp`](10-hash-bloom-filter.cpp) | Hashing | Double-hashed bit-array Bloom Filter (zero false negatives) |

## Compile & Run Any Drill

```powershell
g++ -std=c++17 -Wall -Wextra -Werror "3rd LE/drills/01-tree-traversals-iter.cpp" -o drill.exe
.\drill.exe
```
