int avlNodeH(AVLNode *n) {
    return (n == NULL) ? -1 : n->height;
}

int avlBF(AVLNode *n) {
    return (n == NULL) ? 0 : avlNodeH(n->right) - avlNodeH(n->left);
}

AVLNode *avlLeftRotate(AVLNode **root, AVLNode *n) {
    AVLNode *p = n->parent;
    AVLNode *r = n->right;
    AVLNode *b = r->left;

    r->left = n;
    n->parent = r;
    n->right = b;
    if (b != NULL) b->parent = n;

    r->parent = p;
    if (p == NULL) *root = r;
    else if (p->left == n) p->left = r;
    else p->right = r;

    int lh = avlNodeH(n->left), rh = avlNodeH(n->right);
    n->height = 1 + (lh > rh ? lh : rh);
    lh = avlNodeH(r->left); rh = avlNodeH(r->right);
    r->height = 1 + (lh > rh ? lh : rh);
    return r;
}

AVLNode *avlRightRotate(AVLNode **root, AVLNode *n) {
    AVLNode *p = n->parent;
    AVLNode *l = n->left;
    AVLNode *b = l->right;

    l->right = n;
    n->parent = l;
    n->left = b;
    if (b != NULL) b->parent = n;

    l->parent = p;
    if (p == NULL) *root = l;
    else if (p->left == n) p->left = l;
    else p->right = l;

    int lh = avlNodeH(n->left), rh = avlNodeH(n->right);
    n->height = 1 + (lh > rh ? lh : rh);
    lh = avlNodeH(l->left); rh = avlNodeH(l->right);
    l->height = 1 + (lh > rh ? lh : rh);
    return l;
}

AVLNode *avlRebalance(AVLNode **root, AVLNode *n) {
    int lh = avlNodeH(n->left), rh = avlNodeH(n->right);
    n->height = 1 + (lh > rh ? lh : rh);
    int bf = rh - lh;
    if (bf > 1) {
        if (avlBF(n->right) < 0) avlRightRotate(root, n->right); // RL case
        return avlLeftRotate(root, n);                          // RR case
    }
    if (bf < -1) {
        if (avlBF(n->left) > 0) avlLeftRotate(root, n->left);   // LR case
        return avlRightRotate(root, n);                         // LL case
    }
    return n;
}
