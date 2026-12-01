# Summary 01 — Binary Trees, Traversals & Expression Trees (MP 10)

Companion summary to [`3rd LE/reviewer-src/src/ch01-trees.tex`](../reviewer-src/src/ch01-trees.tex), [`MP 10`](../../MP%2010/README.md), and [`Leaf-it-to-Me`](https://github.com/Llenoxinn/Leaf-it-to-Me).

---

## 1. Core Definitions & Formulas (Edge-Count Convention)

| Metric | Definition | Key Formula / Boundary |
| :--- | :--- | :--- |
| **Depth(`v`)** | Edges on unique path from `root` to `v` | `depth(root) = 0` |
| **Height(`v`)** | Longest downward edge path from `v` to a leaf | `height(leaf) = 0`, `height(NULL) = -1` |
| **Node Bounds** | Height $h \ge 0$ binary tree size | $h + 1 \le n \le 2^{h+1} - 1 \iff \lfloor \log_2 n \rfloor \le h \le n - 1$ |
| **Full Binary Tree** | Every internal node has 2 children | Leaves $L = I + 1$ ($I$ = internal nodes) |

---

## 2. The Four Traversals ($\Theta(n)$ Time)

| Traversal | Order | Implementation | Auxiliary Space |
| :--- | :--- | :--- | :---: |
| **Preorder** | `Root -> Left -> Right` | Recursion / Stack | $O(h)$ |
| **Inorder** | `Left -> Root -> Right` | Recursion / Stack | $O(h)$ |
| **Postorder** | `Left -> Right -> Root` | Recursion / Stack | $O(h)$ |
| **Level Order** | Top-to-bottom, left-to-right | FIFO `Queue` (BFS) | $O(w) \le O(n)$ |

> **Unique Tree Reconstruction:** Preorder + Inorder (or Postorder + Inorder) uniquely reconstructs a binary tree of distinct keys. Preorder + Postorder alone is ambiguous whenever any node has only 1 child.

---

## 3. Expression Trees (`MP 10` — `suchsymbols.cpp`)

- **Structure:** Internal nodes hold operators (`+`, `-`, `*`, `/`); leaves hold operands.
- **Notations:** Preorder = **Prefix**, Inorder (parenthesized) = **Infix**, Postorder = **Postfix** (and postorder evaluates bottom-up).
- **The Left-Associativity Rule:**
  - Find the **rightmost** lowest-precedence operator (`+` or `-` first; `*` or `/` only if no `+`/`-` exists at depth 0).
  - *Why rightmost?* Choosing the rightmost operator places earlier equal-precedence operations into the **left** subtree so they evaluate first: `8-3-2` becomes `(8-3)-2 = 3`, and `48/6/2` becomes `(48/6)/2 = 4`.
  - *Why `long`?* `int` overflows easily on products, while `double` formats large outputs in scientific notation (`2.14748e+09`).

---

## 4. Verified Code References in `3rd LE/`

- [listings/bintree_ops.cpp](../reviewer-src/code/listings/bintree_ops.cpp) — MP 10 parser & evaluator
- [sol/p01.cpp](../reviewer-src/code/sol/p01.cpp) – [sol/p07.cpp](../reviewer-src/code/sol/p07.cpp) — Structural metrics, symmetry, diameter, zigzag BFS, Pre+In build, parenthesized `ExprTree`, LCA & max path sum
- [tracing/t01.cpp](../reviewer-src/code/tracing/t01.cpp) – [tracing/t04.cpp](../reviewer-src/code/tracing/t04.cpp) — Edge-height & associativity traps
