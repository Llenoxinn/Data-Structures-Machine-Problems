# Cheat Sheet 08 — Exam-Day Last-Minute Checklist

1. **Part 1 vs. Part 2 Rule:** Never touch `root`, `items[]`, or `table[]` in a Black-Box ADT (Part 2) question. Never call banned helpers (`search()`, `remove()`, `insert()`) in a Part 1 question!
2. **Pass by `node**` or `node*&`:** Any function that inserts into or empties a tree must modify the caller's root pointer.
3. **Always Update `parent` and `root`:** Especially Case 2/Case 3 BST remove, AVL rotations, and Splay splits.
4. **Update Child Height BEFORE Rotated Root Height** in AVL.
5. **Continue Climbing on AVL `remove()`** (never `break` at first rotation!).
6. **Guard `s + 1 <= size`** before accessing a heap's right child.
7. **In `deleteAt(i)`, Check BOTH Up and Down** percolation.
8. **Use `((x % m) + m) % m`** for negative integers in hashing.
9. **Keep Probing Past Tombstones** on `insert` until `EMPTY` before reusing the first tombstone slot (prevents duplicate inserts!).
10. **Part 2C Complexity Showdown Formula:** *(1) Exact ADT call count $\times$ (2) Avg & Worst per-call cost for every requested backing structure = (3) Simplified Big-$O$.*
