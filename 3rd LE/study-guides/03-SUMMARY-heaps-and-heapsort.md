# Summary 03 — Binary Heaps & Heapsort (MP 13)

Companion summary to [`ch05-heaps.tex`](../reviewer-src/src/ch05-heaps.tex), [`MP 13`](../../MP%2013/README.md), and [`Heap-Heap-Hooray`](https://github.com/Llenoxinn/Heap-Heap-Hooray).

---

## 1. The Two Defining Heap Invariants

1. **Heap-Order Property:**
   - **Min-Heap:** `A[parent] <= A[left]` and `A[parent] <= A[right]`.
   - **Max-Heap:** `A[parent] >= A[left]` and `A[parent] >= A[right]`.
   - *Crucial:* Siblings have **no** relative ordering (a heap is **not** a BST $\implies$ arbitrary search is $O(n)$).
2. **Complete Binary Tree Structural Property:** Filled strictly level-by-level, left-to-right, with zero gaps (`height = floor(log2 n)`).

---

## 2. 1-Indexed vs. 0-Indexed Array Formulas

| Quantity | 1-Indexed (`items[1..size]`) | 0-Indexed (`A[0..n-1]`, MP 13 / Heapsort) |
| :--- | :--- | :--- |
| **Root** | `items[1]` | `A[0]` |
| **Parent of `i`** | `items[i / 2]` ($i > 1$) | `A[(i - 1) / 2]` ($i > 0$) |
| **Left Child** | `items[2 * i]` ($\le \text{size}$) | `A[2 * i + 1]` ($< n$) |
| **Right Child** | `items[2 * i + 1]` ($\le \text{size}$) | `A[2 * i + 2]` ($< n$) |
| **Last Internal** | `size / 2` | `n / 2 - 1` |
| **Leaves** | `size / 2 + 1 .. size` | `n / 2 .. n - 1` |

---

## 3. Core Algorithms & Complexity

| Operation | Time | Space | Key Idea |
| :--- | :---: | :---: | :--- |
| `getMin()` / `getMax()` | $O(1)$ | $O(1)$ | Read root (`items[1]` or `A[0]`) |
| `insert(x)` | $O(\log n)$ | $O(1)$ | Append at end, hole-shift percolate **UP** |
| `extractMin()` / `remove()` | $O(\log n)$ | $O(1)$ | Move last leaf to root, hole-shift percolate **DOWN** |
| `deleteAt(i)` | $O(\log n)$ | $O(1)$ | Replace `items[i]` with `items[size--]`, percolate **UP or DOWN**! |
| `floydBuildHeap` | **$\Theta(n)$** | $O(1)$ | `siftDown` bottom-up from last internal node to root |
| `heapSort` (in-place) | $\Theta(n \log n)$ | $O(1)$ | **Max-Heap** $\to$ Ascending; **Min-Heap** $\to$ Descending |

---

## 4. Verified Code References in `3rd LE/`

- [listings/heap_ops.cpp](../reviewer-src/code/listings/heap_ops.cpp) — MP 13 `isMinHeapArray`, `siftDownMax`, `floydBuildMaxHeap`, `heapSortAsc` / `heapSortDesc`
- [sol/p22.cpp](../reviewer-src/code/sol/p22.cpp) – [sol/p28.cpp](../reviewer-src/code/sol/p28.cpp) — Array & BT validators, `UniqueMinHeap`, `FlexibleMinHeap::deleteAt`, `DualHeap`, `kthSmallestPreserve`, `minCostConnectRopes`, `sortNearlySorted`, `StreamMedian`
- [tracing/t15.cpp](../reviewer-src/code/tracing/t15.cpp) – [tracing/t19.cpp](../reviewer-src/code/tracing/t19.cpp) — Hole-shift counting, descending tail, UP-percolation `deleteAt`
