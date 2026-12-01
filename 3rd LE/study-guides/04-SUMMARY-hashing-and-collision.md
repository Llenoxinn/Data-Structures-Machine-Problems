# Summary 04 — Hashing & Collision Resolution

Companion summary to [`ch06-hashing.tex`](../reviewer-src/src/ch06-hashing.tex) and [`HashbyHash`](https://github.com/Llenoxinn/HashbyHash).

---

## 1. Modulo Hashing, Negative Keys & Birthday Paradox

- **Negative-Safe Hash:** In C/C++, `-8 % 11 == -8`! Always normalize:
  ```cpp
  int hashMod(int x, int m) {
      return ((x % m) + m) % m;
  }
  ```
- **Birthday Paradox:** With $m = 365$ uniform slots, collecting just **23 keys** yields a **> 50%** collision probability.
- **Load Factor:** $\alpha = n / m$ ($n$ keys, $m$ capacity). Closed hashing requires $\alpha \le 1$; open chaining can exceed $1$.

---

## 2. Closed Hashing (Open Addressing)

| Strategy | Probe Sequence | Clustering Behavior |
| :--- | :--- | :--- |
| **Linear Probing** | `(h1 + i) % m` | **Primary clustering** (long adjacent runs merge) |
| **Quadratic Probing** | `(h1 + i*i) % m` | Avoids primary clustering; keeps **secondary clustering** (same `h1` shares path) |
| **Double Hashing** | `(h1 + i * h2) % m` | Avoids **both** primary and secondary clustering ($h_2(x) = R - (x \bmod R)$) |

### Deletion in Linear Probing: Tombstones vs. Backward-Shift
- **NEVER write `EMPTY`** directly when erasing in linear probing — it severs probe chains for downstream keys!
- **Tombstones (`DELETED`):** Searching passes over tombstones; inserting remembers the first tombstone seen, continues scanning until `EMPTY` (to reject duplicates), and inserts at the first tombstone.
- **Backward-Shift Deletion (Zero Tombstones):** Scan forward from hole $h$ to candidate $c$ with home slot $\text{home} = h(\text{keys}[c])$. Shift `keys[c]` into $h$ iff cyclic distance $(h - \text{home} + m) \bmod m < (c - \text{home} + m) \bmod m$.

---

## 3. Open Hashing (Separate Chaining) & Zero-Alloc Rehash

| Bucket Implementation | Search (Avg) | Search (Worst — All Collide) | Weakness |
| :--- | :---: | :---: | :--- |
| **Linked List** | $O(1 + \alpha)$ | $O(n)$ | Linear bucket scan |
| **Unbalanced BST (`hash.cpp`)** | $O(1 + \log \alpha)$ | $O(n)$ | Sorted colliding keys skew BST |
| **Balanced BST (AVL)** | $O(1 + \log \alpha)$ | **$O(\log n)$** | Rotation + height overhead |

- **Zero-Allocation `rehash()`:** Grow capacity to `nextPrime(2 * cap)`, walk every old bucket saving `nxt = cur->next`, recompute `cur->data` modulo `newCap`, and re-splice existing `ChainNode*` pointers directly (`0` node allocations/frees!).

---

## 4. Verified Code References in `3rd LE/`

- [listings/hash_ops.cpp](../reviewer-src/code/listings/hash_ops.cpp) — Negative-safe mod, tombstones, circular backward-shift, double hashing
- [sol/p29.cpp](../reviewer-src/code/sol/p29.cpp) – [sol/p36.cpp](../reviewer-src/code/sol/p36.cpp) — `SortedChainTable`, `ShiftProbeTable`, `QuadDoubleTable`, zero-alloc `DynamicChainTable`, `DualHashTable`, `keepStrictlyUnique`, `firstUniqueStream`, `ExtendedBSTHashTable`
- [tracing/t20.cpp](../reviewer-src/code/tracing/t20.cpp) – [tracing/t25.cpp](../reviewer-src/code/tracing/t25.cpp) — Negative modulo trap, tombstone severing, secondary clustering, rehash density drop
