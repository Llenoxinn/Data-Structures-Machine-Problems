bool isSameTree(BTNode *a, BTNode *b) {
    if (a == NULL && b == NULL) return true;
    if (a == NULL || b == NULL) return false;
    if (a->item != b->item) return false;
    return isSameTree(a->left, b->left) && isSameTree(a->right, b->right);
}

bool isMirrorPair(BTNode *a, BTNode *b) {
    if (a == NULL && b == NULL) return true;
    if (a == NULL || b == NULL) return false;
    if (a->item != b->item) return false;
    return isMirrorPair(a->left, b->right) && isMirrorPair(a->right, b->left);
}

bool isSymmetricTree(BTNode *r) {
    if (r == NULL) return true;
    return isMirrorPair(r->left, r->right);
}

BTNode *invertBinaryTree(BTNode *r) {
    if (r == NULL) return NULL;
    BTNode *tmp = r->left;
    r->left = invertBinaryTree(r->right);
    r->right = invertBinaryTree(tmp);
    return r;
}
