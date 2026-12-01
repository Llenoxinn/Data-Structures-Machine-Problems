# Cheat Sheet 05 — Splay Trees

- **Core Idea:** No balance/height metadata stored. Every `access(x)` splays the found node (or **last non-null node visited before `NULL`**) to `root`.
- **Complexity:** **$O(\log n)$ amortized** per operation; single operation can be $O(n)$ worst case.

| Step | When | Rotation Order |
| :--- | :--- | :--- |
| **Zig** | `p == root` (`g == NULL`) | Rotate `p` (right if left child, else left) |
| **Zig-Zig** | Same-side (`L-L` or `R-R`) | **Rotate `g` FIRST**, then rotate `p` |
| **Zig-Zag** | Opposite (`L-R` or `R-L`) | **Rotate `p` FIRST**, then rotate `g` |

- **Compound Operations:**
  - `join(T1, T2)` (requires all keys in `T1` $<$ all keys in `T2`): Splay `max(T1)` to root (`root->right == NULL`), attach `T2` at `root->right`.
  - `split(x)`: `access(x)`, cut left or right child at root.
  - `insert(x)`: `access(x)`; if missing, split around `x` under new root `x`.
  - `remove(x)`: `access(x)`, delete root, return `join(L, R)`.
