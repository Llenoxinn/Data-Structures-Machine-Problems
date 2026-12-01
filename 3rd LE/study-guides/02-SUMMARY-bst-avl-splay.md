# Summary 02 — BST (MP 11), AVL (MP 12) & Splay Trees

Companion summary to [`ch02-bst.tex`](../reviewer-src/src/ch02-bst.tex), [`ch03-avl.tex`](../reviewer-src/src/ch03-avl.tex), [`ch04-splay.tex`](../reviewer-src/src/ch04-splay.tex), [`MP 11`](../../MP%2011/README.md), [`MP 12`](../../MP%2012/README.md), and [`Leaf-it-to-Me`](https://github.com/Llenoxinn/Leaf-it-to-Me).

---

## 1. Binary Search Tree (BST) Essentials

- **Invariant:** All keys in `v->left` $<$ `v->item` $<$ all keys in `v->right` $\implies$ **Inorder visits keys in ascending sorted order**.
- **MP 11 Lineage (`beMyMasterAncestor.cpp`):**
  - `ancestor(a, b)` requires **proper** ancestry ($a \ne b$), $a$ present, and $b$ reachable downward from $a$.
  - **Inorder `successor(n)`:**
    1. If `n->right != NULL`: leftmost node in `n->right`.
    2. Else climb `parent` while `n == p->right`; first ancestor reached from a left link (or `NULL` if maximum).
  - **Inorder `predecessor(n)`:** Exact mirror (max of `n->left`, else climb while `n == p->left`).
- **Three-Case Deletion & Segfault Prevention:**
  1. **Leaf:** Null parent's child pointer (or `root`), `delete z`.
  2. **One child:** Link parent directly to `child`, set `child->parent = z->parent` (or `root = child`), `delete z`.
  3. **Two children:** Copy `succ = min(z->right)` into `z->item`, then splice & delete `succ` (guaranteed $\le 1$ child!).
- **$O(1)$-Space Iterative `~BST()`:** Null `cur->left` when descending left, null `cur->right` when descending right, and delete via `p = cur->parent` when both children are `NULL`.

---

## 2. AVL Trees (`MP 12` — `avlTree.cpp`)

- **Invariant:** $|h(v.\text{left}) - h(v.\text{right})| \le 1$ at every node; lecture balance factor $\text{bf}(v) = h(R) - h(L) \in \{-1, 0, +1\}$.
- **Fibonacci Height Proof:** $N(h) = 1 + N(h-1) + N(h-2) = F_{h+3} - 1 \implies h < 1.44 \log_2(n + 2) = O(\log n)$ worst case.

| Case | Trigger ($\text{bf} = h_R - h_L$) | Rotation |
| :---: | :--- | :--- |
| **LL** | $\text{bf}(n) = -2$, $\text{bf}(n.\text{left}) \le 0$ | Single `rightRotate(n)` |
| **RR** | $\text{bf}(n) = +2$, $\text{bf}(n.\text{right}) \ge 0$ | Single `leftRotate(n)` |
| **LR** | $\text{bf}(n) = -2$, $\text{bf}(n.\text{left}) = +1$ | `leftRotate(n->left)`, then `rightRotate(n)` |
| **RL** | $\text{bf}(n) = +2$, $\text{bf}(n.\text{right}) = -1$ | `rightRotate(n->right)`, then `leftRotate(n)` |

> **Insert vs. Delete Rule:** Insertion requires at most **one** single or double rotation. Deletion can shorten subtree height and **cascade**, requiring upward checks all the way to `root`.

---

## 3. Splay Trees ($O(\log n)$ Amortized, Zero Balance Metadata)

- **Missing Key Rule:** `access(x)` splays the **last non-null node visited** before falling off to `NULL`.
- **Zig:** Parent `p` is root $\implies$ single rotation at `p`.
- **Zig-Zig (same side):** **Rotate grandparent `g` FIRST**, then parent `p` (crucial for $O(\log n)$ amortized bound!).
- **Zig-Zag (opposite sides):** Rotate parent `p` FIRST, then grandparent `g`.
- **`join(T1, T2)`:** Splay $\max(T_1)$ to root, attach `T2` as `right` child.

---

## 4. Verified Code References in `3rd LE/`

- [sol/p08.cpp](../reviewer-src/code/sol/p08.cpp) – [sol/p21.cpp](../reviewer-src/code/sol/p21.cpp) — Unique BST insert, $O(1)$ destructor, 3-case remove, augmented `OrderStatBST`, Part 2 ADT `rangeExtract`/`hasSameElements`, `DualBST`, full `FullAVL` delete, `SplayCore`/`SplayFull`, and floor/ceil/closest
- [tracing/t05.cpp](../reviewer-src/code/tracing/t05.cpp) – [tracing/t14.cpp](../reviewer-src/code/tracing/t14.cpp) — Skewed probe counts, `node*` trap, 15-insert AVL trace, and 12-node Fibonacci cascading delete
