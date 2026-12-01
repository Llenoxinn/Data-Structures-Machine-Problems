bool bstIsAncestor(BSTNode *root, int a, int b) {
    if (a == b) return false;
    BSTNode *cur = root;
    while (cur != NULL && cur->item != a) {
        cur = (a < cur->item) ? cur->left : cur->right;
    }
    if (cur == NULL) return false;
    while (cur != NULL) {
        if (cur->item == b) return true;
        cur = (b < cur->item) ? cur->left : cur->right;
    }
    return false;
}

bool bstIsDescendant(BSTNode *root, int a, int b) {
    return bstIsAncestor(root, b, a);
}

int bstInorderSuccessor(BSTNode *root, int a, bool &ok) {
    BSTNode *cur = root;
    while (cur != NULL && cur->item != a) {
        cur = (a < cur->item) ? cur->left : cur->right;
    }
    if (cur == NULL) {
        ok = false;
        return a;
    }
    if (cur->right != NULL) {
        BSTNode *t = cur->right;
        while (t->left != NULL) t = t->left;
        ok = true;
        return t->item;
    }
    BSTNode *p = cur->parent;
    while (p != NULL && cur == p->right) {
        cur = p;
        p = p->parent;
    }
    if (p == NULL) {
        ok = false;
        return a;
    }
    ok = true;
    return p->item;
}

int bstInorderPredecessor(BSTNode *root, int a, bool &ok) {
    BSTNode *cur = root;
    while (cur != NULL && cur->item != a) {
        cur = (a < cur->item) ? cur->left : cur->right;
    }
    if (cur == NULL) {
        ok = false;
        return a;
    }
    if (cur->left != NULL) {
        BSTNode *t = cur->left;
        while (t->right != NULL) t = t->right;
        ok = true;
        return t->item;
    }
    BSTNode *p = cur->parent;
    while (p != NULL && cur == p->left) {
        cur = p;
        p = p->parent;
    }
    if (p == NULL) {
        ok = false;
        return a;
    }
    ok = true;
    return p->item;
}
