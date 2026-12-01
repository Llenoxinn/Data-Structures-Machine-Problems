# Cheat Sheet 07 — Hashing & Collision Resolution

- **Negative-Safe Hash:** `((x % m) + m) % m` (fixes C/C++ `-8 % 11 == -8`).
- **Birthday Paradox:** With 365 slots, 23 keys $\implies > 50\%$ collision chance.
- **Closed Hashing (Open Addressing, $\alpha = n/m \le 1$):**
  - **Linear Probing:** `(h + i) % m` $\to$ Primary clustering. Never erase with `EMPTY`! Use `DELETED` tombstones or circular backward-shift: move `c` into hole `h` iff `(h - home + m) % m < (c - home + m) % m`.
  - **Quadratic Probing:** `(h + i*i) % m` $\to$ Eliminates primary clustering, keeps secondary clustering.
  - **Double Hashing:** `(h1 + i * h2) % m` with `h2 = R - (x % R)` $\to$ Eliminates both.
- **Open Hashing (Separate Chaining):**
  - **Linked List:** $O(1+\alpha)$ avg, $O(n)$ worst.
  - **BST (`hash.cpp`):** $O(1+\log\alpha)$ avg, $O(n)$ worst (sorted collisions).
  - **AVL:** $O(1+\log\alpha)$ avg, **$O(\log n)$ worst**.
- **Zero-Alloc `rehash()`:** Grow to `nextPrime(2 * cap)`, transfer `ChainNode*` pointers directly (`0` node allocations).
