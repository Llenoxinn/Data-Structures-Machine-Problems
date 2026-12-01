# Part 2C Complexity Comparison Showdown

Unified answer templates for CMSC 123 Exam Part 2C questions: *"What is the time complexity of your ADT solution under alternative underlying implementations? Explain in full."*

---

## 1. Master Operation Cost Reference

Let $n$ = stored elements, $m$ = hash table capacity, and load factor $\alpha = n / m$.

| Backing Structure | `search(x)` Avg / Worst | `insert(x)` Avg / Worst | `remove(x)` Avg / Worst | `minimum()` / `maximum()` |
| :--- | :---: | :---: | :---: | :---: |
| **Unsorted List / Array** | $O(n)$ / $O(n)$ | $O(1)$ / $O(1)$ *(or $O(n)$ no-dups)* | $O(n)$ / $O(n)$ | $O(n)$ |
| **Sorted Array / Vector** | $O(\log n)$ / $O(\log n)$ | $O(n)$ / $O(n)$ *(shifting)* | $O(n)$ / $O(n)$ *(shifting)* | $O(1)$ |
| **Unbalanced BST** | $O(\log n)$ / **$O(n)$** | $O(\log n)$ / **$O(n)$** | $O(\log n)$ / **$O(n)$** | $O(h)$ — Worst **$O(n)$** |
| **AVL Tree** | **$O(\log n)$** / **$O(\log n)$** | **$O(\log n)$** / **$O(\log n)$** | **$O(\log n)$** / **$O(\log n)$** | **$O(\log n)$** worst |
| **Splay Tree** | $O(\log n)^*$ / $O(n)$ | $O(\log n)^*$ / $O(n)$ | $O(\log n)^*$ / $O(n)$ | $O(\log n)^*$ |
| **Binary Heap** | $O(n)$ / $O(n)$ | $O(\log n)$ / $O(\log n)$ |Root extract $O(\log n)$ | Root $O(1)$, opposite $O(n)$ |
| **Linear Probing** | $O(1)$ / $O(n)$ | $O(1)$ / $O(n)$ | $O(1)$ / $O(n)$ | — |
| **LL Separate Chaining** | $O(1+\alpha)$ / $O(n)$ | $O(1+\alpha)$ / $O(n)$ | $O(1+\alpha)$ / $O(n)$ | — |
| **BST Chaining (`hash.cpp`)** | $O(1+\log\alpha)$ / $O(n)$ | $O(1+\log\alpha)$ / $O(n)$ | $O(1+\log\alpha)$ / $O(n)$ | — |
| **AVL Chaining** | $O(1+\log\alpha)$ / $O(\log n)$ | $O(1+\log\alpha)$ / $O(\log n)$ | $O(1+\log\alpha)$ / $O(\log n)$ | — |

*\*Amortized bound across a sequence of $m$ operations.*

---

## 2. How to Structure a Full Part 2C Written Proof (3-Step Template)

Always earn full credit by writing all three steps explicitly:

1. **Count ADT Calls:** State exactly how many times your algorithm invokes each ADT operation as a function of $n$ (e.g., *"the loop drains all $n$ elements using $n$ calls to `minimum()`, $n$ calls to `remove()`, and $n$ calls to `insert()`"*).
2. **Substitute Per-Operation Cost per Implementation:** Plug in **both Average Case and Worst Case** for each backing structure (explicitly noting why Unbalanced BST degrades on sorted keys, why Sorted Array shifts on front removal, and why Hash tables degrade when all keys collide into one cluster/chain).
3. **Multiply & Simplify:** Multiply call count $\times$ per-operation cost and state the final simplified Big-$O$.

---

## 3. Worked Showdown Examples

### Example A: `rangeExtract(OrderedSet &T, lo, hi)` (Draining via `minimum` + `remove` + `insert`)

- **ADT Calls:** $n$ calls to `minimum()`, $n$ calls to `remove()`, and $n$ calls to `insert()`.
- **Unsorted Linked List:** `minimum()` scans all remaining nodes ($O(n)$); $n \times O(n) = \mathbf{O(n^2)}$.
- **Sorted Array:** `minimum()` at index $0$ is $O(1)$, **but** `remove(min)` shifts all remaining elements left ($O(n)$), and re-inserting or removing unsorted items shifts $O(n)$ $\implies \mathbf{O(n^2)}$.
- **Unbalanced BST:**
  - *Average (balanced):* $h = O(\log n) \implies n \times O(\log n) = \mathbf{O(n \log n)}$.
  - *Worst (skewed chain from sorted inserts):* Removing/re-inserting sorted keys visits depth $\Theta(n)$ $\implies n \times O(n) = \mathbf{O(n^2)}$.
- **AVL Tree:** Strict $h < 1.44 \log_2(n + 2)$ guarantees every call is $O(\log n)$ worst-case $\implies \mathbf{O(n \log n)}$ **worst-case**.
- **Splay Tree:** Each operation is $O(\log n)$ amortized $\implies \mathbf{O(n \log n)}$ **amortized**.

### Example B: `firstUniqueStream(stream)` (`HashMap` + `Queue`)

- **ADT Calls:** $n$ queue pushes/pops ($O(1)$ each) + $\Theta(n)$ calls to `HashMap::put` / `get`.
- **Linear Probing:** Avg $\alpha < 0.7 \implies O(1)$ per lookup $\implies \mathbf{O(n)}$ avg; Worst (full table / primary cluster) $\implies O(n)$ per lookup $\implies \mathbf{O(n^2)}$ worst.
- **LL Separate Chaining:** Avg $\alpha = O(1) \implies \mathbf{O(n)}$; Worst (all keys collide into 1 bucket) $\implies \mathbf{O(n^2)}$.
- **BST Separate Chaining (`hash.cpp`):** Avg $O(1 + \log \alpha) \implies \mathbf{O(n)}$; Worst (all keys collide in sorted order into 1 skewed BST) $\implies \mathbf{O(n^2)}$ *(improved to $\mathbf{O(n \log n)}$ worst-case if buckets use AVL trees!)*.
