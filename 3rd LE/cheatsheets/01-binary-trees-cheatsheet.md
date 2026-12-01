# Cheat Sheet 01 — Binary Trees & Traversals

| Rule / Metric | Formula / Convention | Exam Trap |
| :--- | :--- | :--- |
| **Edge height** | `height(NULL) = -1`, `height(leaf) = 0` | Do NOT return `0` for `NULL` |
| **Depth** | `depth(root) = 0` | Edges from root down to node |
| **Nodes vs. Height** | `h + 1 <= n <= 2^(h+1) - 1` | Height range `floor(log2 n) <= h <= n - 1` |
| **Full Binary Tree** | `Leaves = Internal + 1` | Every internal node has exactly 2 children |
| **Preorder** | `Root -> Left -> Right` | `O(n)` time, `O(h)` stack space |
| **Inorder** | `Left -> Root -> Right` | Sorted ascending if BST |
| **Postorder** | `Left -> Right -> Root` | Bottom-up evaluation / safe recursive delete |
| **Level Order (BFS)** | Queue FIFO; snapshot `q.size()` per level | `O(w) <= O(n)` queue space |
| **Unique Rebuild** | `Pre + In` or `Post + In` | `Pre + Post` alone fails on 1-child nodes |
| **Diameter** | `max_v ((lh + 1) + (rh + 1))` | Must return single pass `O(n)` bottom-up |
