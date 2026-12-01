# Flashcards 06 — Complexity Showdowns & Exam Traps

<details><summary>1. What is the 3-step template for every CMSC 123 Part 2C complexity question?</summary>
(1) State exact ADT call counts as a function of <code>n</code>; (2) state average AND worst-case cost per call for each requested implementation; (3) multiply and simplify Big-O.
</details>

<details><summary>2. Why is <code>rangeExtract</code> (draining via minimum + remove + insert) O(n^2) on a Sorted Array?</summary>
Even though <code>minimum()</code> is <code>O(1)</code> at index 0, removing the front (and re-inserting out-of-order items) shifts <code>Theta(n)</code> items per call: <code>n * O(n) = O(n^2)</code>.
</details>

<details><summary>3. Compare <code>rangeExtract</code> on Unbalanced BST vs. AVL Tree.</summary>
Unbalanced BST: <code>O(n log n)</code> average, <code>O(n^2)</code> worst (skewed chain). AVL Tree: <code>O(n log n)</code> guaranteed worst case.
</details>

<details><summary>4. Why is <code>isContiguousRange(BST &amp;t)</code> O(h) time and O(1) space without destroying t?</summary>
Because <code>BST</code> holds unique integers, <code>(long long)t.maximum() - t.minimum() == t.getSize() - 1</code> holds iff all integers in <code>[min, max]</code> are present.
</details>

<details><summary>5. What is the complexity of <code>longestConsecutiveSequence</code> and why is it NOT O(n^2)?</summary>
<code>O(n)</code> expected time: the inner <code>while (search(cur + 1))</code> runs ONLY when <code>a[i] - 1</code> is absent (sequence heads), visiting each array value at most twice.
</details>

<details><summary>6. Why is <code>keepStrictlyUnique(queue)</code> O(n) average and O(n^2) worst?</summary>
Two FIFO queue passes of <code>n</code> steps each call <code>HashMap::put/get</code> <code>2n</code> times; average lookup is <code>O(1)</code>, worst-case full collision is <code>O(n)</code> per lookup.
</details>

<details><summary>7. Why does <code>MinMaxBag</code> (dual heap lazy delete) achieve O(log n) amortized?</summary>
Each inserted element is pushed once into <code>MinHeap</code> and once into <code>MaxHeap</code>, and discarded at most once from each during lazy cleanup.
</details>

<details><summary>8. What happens if you use <code>std::priority_queue</code> or touch <code>root</code> in Part 2?</summary>
Violates CMSC 123 black-box ADT rules and forfeits credit even with correct output.
</details>

<details><summary>9. State Floyd buildHeap vs. Heapsort vs. AVL sort time and space.</summary>
Floyd build: <code>O(n)</code>, <code>O(1)</code> space. Heapsort: <code>O(n log n)</code>, <code>O(1)</code> space. AVL sort: <code>O(n log n)</code>, <code>O(n)</code> node space.
</details>

<details><summary>10. What single bug breaks <code>RandomizedSet::remove(lastElement)</code>?</summary>
Putting <code>indexOf.put(last, idx)</code> AFTER <code>indexOf.remove(val)</code> when <code>last == val</code> re-inserts the removed key back into the map! Update first, then remove.
</details>
