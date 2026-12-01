# Flashcards 01 — Binary Trees & Expression Trees

<details><summary>1. What are height(NULL) and height(single node) under the edge-count convention?</summary>
<code>height(NULL) = -1</code> and <code>height(leaf) = 0</code>.
</details>

<details><summary>2. How many leaves L does a full binary tree with I internal nodes have?</summary>
<code>L = I + 1</code> (because total edges = <code>2*I = n - 1 = (I + L) - 1</code>).
</details>

<details><summary>3. Why can Preorder + Postorder NOT uniquely determine a general binary tree?</summary>
When a node has only 1 child, both left-child-only and right-child-only emit the identical Preorder and Postorder sequences. Inorder is needed to separate left and right subtrees.
</details>

<details><summary>4. How do Euler-tour visits map to Preorder, Inorder, and Postorder?</summary>
1st visit (left side) = Preorder; 2nd visit (bottom) = Inorder; 3rd visit (right side) = Postorder.
</details>

<details><summary>5. What is the auxiliary space complexity of recursive DFS vs. BFS level-order?</summary>
Recursive DFS: <code>O(h)</code> call-stack space. BFS level-order: <code>O(w)</code> queue space where <code>w <= ceil(n/2) = O(n)</code>.
</details>

<details><summary>6. Why does MP 10 select the RIGHTMOST lowest-precedence operator?</summary>
Scanning for the rightmost operator puts everything on the left into the left subtree so it evaluates first, preserving left-to-right associativity (e.g. <code>8-3-2 = (8-3)-2 = 3</code>).
</details>

<details><summary>7. Why does MP 10 evaluate into <code>long</code> instead of <code>int</code> or <code>double</code>?</summary>
32-bit <code>int</code> overflows on large products, whereas <code>double</code> formats values like <code>2.14748e+09</code> in scientific notation.
</details>

<details><summary>8. How do you avoid O(n^2) when computing binary tree diameter?</summary>
Return subtree height from a single bottom-up DFS while updating <code>bestDia = max(bestDia, (lh + 1) + (rh + 1))</code> at every node in <code>Theta(n)</code> total time.
</details>

<details><summary>9. Why must you snapshot <code>q.size()</code> at the start of each BFS level?</summary>
Because pushing children inside the level loop changes <code>q.size()</code> on every iteration.
</details>

<details><summary>10. What should <code>maxPathSum</code> initialize <code>bestSum</code> to?</summary>
<code>INT_MIN</code> (never <code>0</code>), so all-negative trees return the largest single node value rather than <code>0</code>.
</details>
