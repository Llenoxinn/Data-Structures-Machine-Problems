# Flashcards 04 — Binary Heaps & Heapsort (MP 13)

<details><summary>1. What two properties must EVERY binary heap satisfy?</summary>
(1) Heap-order property (parent <= children for Min-Heap) AND (2) Complete Binary Tree structural property (no gaps left-to-right).
</details>

<details><summary>2. Compare 1-indexed vs. 0-indexed parent and child formulas.</summary>
1-indexed: parent <code>i/2</code>, left <code>2i</code>, right <code>2i+1</code>. 0-indexed: parent <code>(i-1)/2</code>, left <code>2i+1</code>, right <code>2i+2</code>.
</details>

<details><summary>3. Where are all leaves located in a 1-indexed heap of size n?</summary>
Indices <code>n/2 + 1</code> through <code>n</code>. (Last internal node is <code>n/2</code>.)
</details>

<details><summary>4. Why is Floyd's bottom-up <code>buildHeap</code> Theta(n) instead of O(n log n)?</summary>
Half of all nodes are leaves (0 work), a quarter sift at most 1 step, an eighth at most 2 steps: total sum <= <code>n * sum(h / 2^(h+1)) = O(n)</code>.
</details>

<details><summary>5. Why is hole-shift faster than swapping at every level?</summary>
Hole-shift performs 1 write per level instead of 3 assignments per swap, writing the displaced key once at the end.
</details>

<details><summary>6. Why must <code>deleteAt(idx)</code> check upward percolation too?</summary>
The replacement <code>items[size]</code> may come from another branch and be smaller than <code>items[idx / 2]</code>.
</details>

<details><summary>7. Which heap type gives ascending vs. descending in-place Heapsort?</summary>
Max-Heap yields ascending order (maxima pile at the tail); Min-Heap yields descending order (minima pile at the tail).
</details>

<details><summary>8. Where can the second smallest and largest keys sit in an n-element Min-Heap?</summary>
Second smallest is at <code>items[2]</code> or <code>items[3]</code> (<code>O(1)</code>); largest can be ANY leaf in <code>size/2 + 1 .. size</code> (<code>Theta(n)</code> worst case).
</details>

<details><summary>9. Why must <code>sortNearlySorted(a, n, k)</code> use a heap of size k + 1?</summary>
An element sorted to index 0 could initially sit at index <code>k</code>, spanning <code>k + 1</code> candidates (<code>0..k</code>).
</details>

<details><summary>10. How do two heaps track a running median in O(log n) insert and O(1) peek?</summary>
<code>MaxHeap lower</code> stores the smaller half and <code>MinHeap upper</code> stores the larger half, maintaining <code>lower.size == upper.size</code> or <code>upper.size + 1</code>.
</details>
