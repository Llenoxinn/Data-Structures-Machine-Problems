# Flashcards 05 — Hashing & Collision Resolution

<details><summary>1. How do you hash negative integers safely into [0, m - 1] in C/C++?</summary>
<code>((x % m) + m) % m</code>, because raw <code>x % m</code> stays negative when <code>x &lt; 0</code>.
</details>

<details><summary>2. What does the Birthday Paradox say for 365 hash buckets?</summary>
Just 23 keys already give &gt; 50% collision probability even with a perfectly uniform hash function.
</details>

<details><summary>3. Why does writing EMPTY on erase break linear probing?</summary>
Search stops at the first <code>EMPTY</code> slot, so clearing an interior cell cuts off keys placed further along the probe chain.
</details>

<details><summary>4. What mistake happens if linear-probing insert stops at the first tombstone immediately?</summary>
It could insert a duplicate copy of a key that already resides further down past that tombstone. Keep probing until <code>EMPTY</code> (or duplicate hit), then insert at the first tombstone seen.
</details>

<details><summary>5. Compare primary clustering vs. secondary clustering vs. double hashing.</summary>
Linear probing forms contiguous clusters (primary clustering). Quadratic probing avoids contiguous runs yet identical <code>h1(x)</code> share paths (secondary clustering). Double hashing varies step <code>h2(x)</code> by key, breaking both.
</details>

<details><summary>6. What is the exact circular condition to shift keys[c] back into hole h?</summary>
Move iff cyclic distance <code>(h - home + m) % m &lt; (c - home + m) % m</code>, where <code>home = hashMod(keys[c], m)</code>.
</details>

<details><summary>7. Compare LL Chaining vs. BST Chaining (hash.cpp) in the worst case.</summary>
Both degrade to <code>O(n)</code> when all keys collide into one bucket (sorted collisions skew an unbalanced BST); switching buckets to AVL bounds worst case to <code>O(log n)</code>.
</details>

<details><summary>8. How does zero-allocation <code>rehash()</code> preserve node pointers?</summary>
It walks old buckets saving <code>nxt = cur->next</code> and splices the exact existing <code>ChainNode*</code> nodes into <code>newTable[hashMod(cur->data, newCap)]</code> without calling <code>new</code> or <code>insert()</code>.
</details>

<details><summary>9. Why does <code>subarraySumEqualsK</code> seed the prefix map with <code>put(0, 1)</code>?</summary>
To count subarrays starting at index 0 whose prefix sum equals <code>k</code> directly.
</details>

<details><summary>10. How does <code>DualHashTable</code> avoid wasting space?</summary>
Store an <code>owner[idx]</code> tag (1 or 2) in one shared array so either table can grow past <code>CAP / 2</code> while <code>size1 + size2 &lt; CAP</code>.
</details>
