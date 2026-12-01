// O(1) AVL rotations & 4-case rebalancing on AVLNode (lib/avl.h).
int p16H(AVLNode *t) {
    return (t == NULL) ? -1 : t->height;
}

int p16BF(AVLNode *t) {
    return (t == NULL) ? 0 : p16H(t->left) - p16H(t->right); // left-minus-right
}

void p16UpdateH(AVLNode *t) {
    int lh = p16H(t->left);
    int rh = p16H(t->right);
    t->height = 1 + (lh > rh ? lh : rh);
}

AVLNode *p16RightRotate(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *b = x->right;
    AVLNode *p = y->parent;

    x->right = y;
    y->parent = x;
    y->left = b;
    if (b != NULL) b->parent = y;

    x->parent = p;
    if (p != NULL) {
        if (p->left == y) p->left = x;
        else p->right = x;
    }

    p16UpdateH(y);
    p16UpdateH(x);
    return x;
}

AVLNode *p16LeftRotate(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *b = y->left;
    AVLNode *p = x->parent;

    y->left = x;
    x->parent = y;
    x->right = b;
    if (b != NULL) b->parent = x;

    y->parent = p;
    if (p != NULL) {
        if (p->left == x) p->left = y;
        else p->right = y;
    }

    p16UpdateH(x);
    p16UpdateH(y);
    return y;
}

AVLNode *p16Rebalance(AVLNode *u) {
    if (u == NULL) return NULL;
    p16UpdateH(u);
    int b = p16BF(u);
    if (b > 1) {
        if (p16BF(u->left) < 0) u->left = p16LeftRotate(u->left); // LR
        return p16RightRotate(u);                                 // LL
    }
    if (b < -1) {
        if (p16BF(u->right) > 0) u->right = p16RightRotate(u->right); // RL
        return p16LeftRotate(u);                                      // RR
    }
    return u;
}
