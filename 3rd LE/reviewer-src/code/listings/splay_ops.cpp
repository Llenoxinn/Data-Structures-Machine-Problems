void splayRotL(SplayNode **root, SplayNode *x) {
    SplayNode *y = x->right;
    SplayNode *p = x->parent;
    x->right = y->left;
    if (y->left != NULL) y->left->parent = x;
    y->left = x;
    x->parent = y;
    y->parent = p;
    if (p == NULL) *root = y;
    else if (p->left == x) p->left = y;
    else p->right = y;
}

void splayRotR(SplayNode **root, SplayNode *x) {
    SplayNode *y = x->left;
    SplayNode *p = x->parent;
    x->left = y->right;
    if (y->right != NULL) y->right->parent = x;
    y->right = x;
    x->parent = y;
    y->parent = p;
    if (p == NULL) *root = y;
    else if (p->left == x) p->left = y;
    else p->right = y;
}

void splayStep(SplayNode **root, SplayNode *x) {
    SplayNode *p = x->parent;
    if (p == NULL) return;
    SplayNode *g = p->parent;
    if (g == NULL) {                                // Zig
        if (x == p->left) splayRotR(root, p);
        else splayRotL(root, p);
    } else if (x == p->left && p == g->left) {      // Zig-Zig (LL): g first
        splayRotR(root, g);
        splayRotR(root, p);
    } else if (x == p->right && p == g->right) {    // Zig-Zig (RR): g first
        splayRotL(root, g);
        splayRotL(root, p);
    } else if (x == p->right && p == g->left) {     // Zig-Zag (LR): p first
        splayRotL(root, p);
        splayRotR(root, g);
    } else {                                        // Zig-Zag (RL): p first
        splayRotR(root, p);
        splayRotL(root, g);
    }
}

SplayNode *splayJoin(SplayNode *t1, SplayNode *t2) {
    if (t1 == NULL) return t2;
    if (t2 == NULL) return t1;
    SplayNode *m = t1;
    while (m->right != NULL) m = m->right;
    while (m->parent != NULL) splayStep(&t1, m);
    t1->right = t2;
    t2->parent = t1;
    return t1;
}

void splaySplit(SplayNode *t, int key, SplayNode **t1, SplayNode **t2) {
    if (t == NULL) {
        *t1 = *t2 = NULL;
        return;
    }
    SplayNode *cur = t;
    SplayNode *last = NULL;
    while (cur != NULL) {
        last = cur;
        if (key == cur->item) break;
        cur = (key < cur->item) ? cur->left : cur->right;
    }
    SplayNode *target = (cur != NULL) ? cur : last;
    while (target->parent != NULL) splayStep(&t, target);
    if (t->item <= key) {
        *t1 = t;
        *t2 = t->right;
        t->right = NULL;
        if (*t2 != NULL) (*t2)->parent = NULL;
    } else {
        *t1 = t->left;
        *t2 = t;
        t->left = NULL;
        if (*t1 != NULL) (*t1)->parent = NULL;
    }
}
