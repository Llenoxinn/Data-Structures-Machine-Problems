// Complete 3-case parent-linked BST deletion on BSTNode (lib/bst.h).
bool safeBstRemove(BSTNode **root, int x) {
    BSTNode *z = *root;
    while (z != NULL && z->item != x) {
        z = (x < z->item) ? z->left : z->right;
    }
    if (z == NULL) return false;

    if (z->left != NULL && z->right != NULL) {
        BSTNode *succ = z->right;
        while (succ->left != NULL) succ = succ->left;
        z->item = succ->item;
        z = succ; // succ has no left child -> Case 1 or Case 2
    }

    BSTNode *child = (z->left != NULL) ? z->left : z->right;
    if (child != NULL) child->parent = z->parent;

    if (z->parent == NULL) {
        *root = child;
    } else if (z->parent->left == z) {
        z->parent->left = child;
    } else {
        z->parent->right = child;
    }

    delete z;
    return true;
}
