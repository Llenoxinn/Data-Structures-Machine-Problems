BSTNode *bstSearch(BSTNode *r, int x) {
    while (r != NULL) {
        if (x == r->item) return r;
        if (x < r->item) r = r->left;
        else r = r->right;
    }
    return NULL;
}

BSTNode *bstMin(BSTNode *r) {
    if (r == NULL) return NULL;
    while (r->left != NULL) r = r->left;
    return r;
}

BSTNode *bstMax(BSTNode *r) {
    if (r == NULL) return NULL;
    while (r->right != NULL) r = r->right;
    return r;
}

BSTNode *bstSuccessor(BSTNode *n) {
    if (n == NULL) return NULL;
    if (n->right != NULL) return bstMin(n->right);
    BSTNode *p = n->parent;
    while (p != NULL && n == p->right) {
        n = p;
        p = p->parent;
    }
    return p;
}

bool bstRemoveNode(BSTNode **r, int x) {
    BSTNode *z = bstSearch(*r, x);
    if (z == NULL) return false;

    if (z->left != NULL && z->right != NULL) {
        BSTNode *succ = bstMin(z->right);
        z->item = succ->item;
        z = succ;                           // reduces to Case 1 or Case 2
    }

    BSTNode *child = (z->left != NULL) ? z->left : z->right;
    if (child != NULL) child->parent = z->parent;

    if (z->parent == NULL) {
        *r = child;
    } else if (z->parent->left == z) {
        z->parent->left = child;
    } else {
        z->parent->right = child;
    }
    delete z;
    return true;
}
