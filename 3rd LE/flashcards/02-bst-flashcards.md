# Flashcards 02 — Binary Search Trees (MP 11)

<details><summary>1. Which traversal prints any valid BST's keys in sorted ascending order?</summary>
Inorder traversal (<code>Left -> Root -> Right</code>) in <code>Theta(n)</code> time.
</details>

<details><summary>2. What does MP 11's <code>ancestor(a, a)</code> return and why?</summary>
<code>false</code> — MP 11 queries strict/proper ancestors only.
</details>

<details><summary>3. State the two cases of finding <code>successor(n)</code> with parent pointers.</summary>
Case A: if <code>n->right != NULL</code>, return <code>min(n->right)</code>. Case B: climb <code>parent</code> pointers while <code>n == p->right</code>; first left-up ancestor (or <code>NULL</code> if max).
</details>

<details><summary>4. Why does BST <code>remove()</code> Case 3 (two children) always reduce to Case 1 or Case 2?</summary>
The inorder successor <code>min(z->right)</code> is leftmost in <code>z->right</code>, so its <code>left</code> child is guaranteed <code>NULL</code> (at most 1 child).
</details>

<details><summary>5. Why can <code>~BST()</code> crash with a segfault even when <code>search()</code> passes?</summary>
Leaving dangling pointers (forgetting to null the parent's link, failing to update <code>root</code>, or forgetting <code>child->parent</code>) causes use-after-free when the destructor traverses every pointer.
</details>

<details><summary>6. How does iterative <code>~BST()</code> run in O(1) extra space without recursion?</summary>
Descend left while clearing <code>cur->left = NULL</code>, else descend right while clearing <code>cur->right = NULL</code>; when leaf, save <code>p = cur->parent</code>, <code>delete cur</code>, and move to <code>p</code>.
</details>

<details><summary>7. Why is checking <code>cur->left->item < cur->item</code> NOT enough to validate a BST?</summary>
Every node in the ENTIRE left subtree must be <code>< cur->item</code>, not just the immediate child; validate with 64-bit <code>(lo, hi)</code> bounds.
</details>

<details><summary>8. What sequence turns a BST into height <code>n - 1</code>?</summary>
Already-sorted or reverse-sorted insertion sequences (e.g., <code>10, 20, 30, ...</code>).
</details>

<details><summary>9. How does <code>OrderStatBST</code> answer <code>kthSmallest(k)</code> in O(h)?</summary>
Store subtree node count <code>sz</code> at every node and compare <code>k</code> against <code>sz(left) + 1</code>.
</details>

<details><summary>10. In <code>DualBST</code>, what happens on <code>extractMin</code> when the min node has a right child?</summary>
Promote <code>mn->right</code> to take <code>mn</code>'s spot, update <code>mn->right->parent = mn->parent</code> (or update <code>root</code>), then <code>delete mn</code>.
</details>
