# Cheat Sheet 03 — Binary Search Trees (MP 11)

- **Invariant:** `left subtree < node->item < right subtree` (Inorder = sorted).
- **MP 11 Lineage (`beMyMasterAncestor.cpp`):**
  - `ancestor(a, b)`: `false` if `a == b` (proper only!); walk to `a`, then search down for `b`.
  - `descendant(a, b)`: `ancestor(b, a)`.
  - `successor(n)`: `min(n->right)` if right exists; else climb `parent` while `n == p->right`.
  - `predecessor(n)`: `max(n->left)` if left exists; else climb `parent` while `n == p->left`.
- **3-Case Delete (`remove`):**
  1. **Leaf:** Unlink parent (or `root = NULL`), `delete z`.
  2. **One child:** Set `parent->child = child`, **`child->parent = parent`**, `delete z`.
  3. **Two children:** Copy `succ = min(z->right)` into `z`, then delete `succ` (reduces to Case 1 or 2).
- **O(1)-Space `~BST()`:** Null `cur->left` going left, null `cur->right` going right, delete when leaf & ascend via `cur->parent`.
- **Skewed Worst Case:** Sorted inserts $\implies h = n - 1 \implies \Theta(n)$ ops.
