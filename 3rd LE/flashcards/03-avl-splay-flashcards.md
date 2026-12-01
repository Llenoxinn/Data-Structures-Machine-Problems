# Flashcards 03 — AVL (MP 12) & Splay Trees

<details><summary>1. What is the AVL balance invariant in lecture notation?</summary>
<code>|h(R) - h(L)| <= 1</code> at every node (balance factor <code>bf = h(R) - h(L) in {-1, 0, +1}</code>).
</details>

<details><summary>2. What is the minimum node recurrence N(h) for an AVL tree of height h?</summary>
<code>N(0) = 1, N(1) = 2, N(h) = 1 + N(h-1) + N(h-2) = F_{h+3} - 1</code>, proving <code>h < 1.44 * log2(n + 2)</code>.
</details>

<details><summary>3. Name the rotation(s) for LL, RR, LR, and RL imbalances.</summary>
LL: <code>rightRotate(n)</code>. RR: <code>leftRotate(n)</code>. LR: <code>leftRotate(n->left)</code> then <code>rightRotate(n)</code>. RL: <code>rightRotate(n->right)</code> then <code>leftRotate(n)</code>.
</details>

<details><summary>4. Which node's height MUST be updated first after a single rotation?</summary>
Update the moved-down old subtree root first, then the promoted new subtree root.
</details>

<details><summary>5. Why does AVL <code>insert()</code> stop after one fix while <code>remove()</code> can cascade?</summary>
Insert increases subtree height and a rotation restores it to pre-insert height; deletion can shrink a subtree by 1, triggering further +-2 imbalances all the way to <code>root</code>.
</details>

<details><summary>6. What does MP 12 <code>search(x)</code> print?</summary>
The count of inspected nodes followed by <code>FOUND</code> or <code>!FOUND</code>.
</details>

<details><summary>7. In a Splay Tree, what happens when <code>access(x)</code> does not find x?</summary>
It splays the last non-null node visited before reaching <code>NULL</code> to the root.
</details>

<details><summary>8. In Splay Zig-Zig, do you rotate parent p or grandparent g first?</summary>
Rotate grandparent <code>g</code> FIRST, then parent <code>p</code> (necessary for the <code>O(log n)</code> amortized bound).
</details>

<details><summary>9. In Splay Zig-Zag, do you rotate p or g first?</summary>
Rotate parent <code>p</code> FIRST, then grandparent <code>g</code> (identical to AVL LR/RL double rotation).
</details>

<details><summary>10. What precondition must hold for <code>splayJoin(T1, T2)</code>?</summary>
Every key in <code>T1</code> must be strictly less than every key in <code>T2</code>.
</details>
