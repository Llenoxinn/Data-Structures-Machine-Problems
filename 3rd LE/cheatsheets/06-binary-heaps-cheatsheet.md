# Cheat Sheet 06 — Binary Heaps & Heapsort (MP 13)

- **Two Mandatory Invariants:** (1) Heap-order (`parent <= child` for Min-Heap) AND (2) Complete Binary Tree (no level gaps, filled strictly left-to-right).
- **Index Formulas:**
  - **1-indexed (`1..size`):** root `1`, parent `i/2`, left `2*i`, right `2*i+1`, last internal `size/2`, leaves `size/2 + 1 .. size`.
  - **0-indexed (`0..n-1`):** root `0`, parent `(i-1)/2`, left `2*i+1`, right `2*i+2`, last internal `n/2 - 1`.
- **Hole-Shift Optimization:** Save percolating key `x` once; shift parents/children (`1` write/level) until resting slot, then write `x` once.
- **Floyd's `buildHeap`:** Sift down from last internal node to root $\implies$ **$\Theta(n)$ time** (vs. $O(n \log n)$ repeated `insert`).
- **In-Place Heapsort ($\Theta(n \log n)$ time, $O(1)$ space):** Max-Heap $\to$ Ascending; Min-Heap $\to$ Descending.
- **`deleteAt(idx)` Trap:** Replace `items[idx] = items[size--]`, then **percolate UP if `< parent`, else DOWN**.
- **Search / Max in Min-Heap:** Both take **$O(n)$** (max sits among leaves `size/2 + 1 .. size`).
