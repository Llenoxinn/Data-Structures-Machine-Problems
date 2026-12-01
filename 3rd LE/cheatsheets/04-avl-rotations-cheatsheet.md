# Cheat Sheet 04 — AVL Rotations (MP 12)

- **Invariant:** `|h(L) - h(R)| <= 1`; lecture balance factor `bf(n) = h(R) - h(L)` in `{-1, 0, +1}`.
- **Minimum Nodes:** `N(0)=1, N(1)=2, N(2)=4, N(3)=7, N(4)=12` (`N(h) = F_{h+3} - 1`, `h < 1.44 log2(n+2)`).

| Case | Condition (`bf = h_R - h_L`) | Action |
| :---: | :--- | :--- |
| **LL** | `bf(n) = -2`, `bf(n->left) <= 0` | `rightRotate(n)` |
| **RR** | `bf(n) = +2`, `bf(n->right) >= 0` | `leftRotate(n)` |
| **LR** | `bf(n) = -2`, `bf(n->left) = +1` | `leftRotate(n->left)`, then `rightRotate(n)` |
| **RL** | `bf(n) = +2`, `bf(n->right) = -1` | `rightRotate(n->right)`, then `leftRotate(n)` |

- **Height Update Order:** Always update **moved-down old root** (`n->height`) **BEFORE** new subtree root (`r->height` or `l->height`)!
- **Insert vs. Delete:** Insert stops after **1** rotation (single or double). Delete can **cascade** all the way up to `root`.
- **MP 12 Search:** Count comparisons at every inspected node (`count++`), print `<count> FOUND` or `<count> !FOUND`.
