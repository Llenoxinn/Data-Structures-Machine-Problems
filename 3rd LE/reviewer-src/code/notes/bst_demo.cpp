// libs: lib/bst.h
void printInorder(BSTNode *r) {
    if (r == NULL) return;
    printInorder(r->left);
    printf("%d ", r->item);
    printInorder(r->right);
}

void printLevel(BSTNode *r) {
    if (r == NULL) return;
    queue<BSTNode *> q;
    q.push(r);
    while (!q.empty()) {
        BSTNode *c = q.front();
        q.pop();
        printf("%d ", c->item);
        if (c->left != NULL) q.push(c->left);
        if (c->right != NULL) q.push(c->right);
    }
}

int main() {
    BST t;
    int vals[] = {50, 25, 36, 10, 80, 91, 84, 29};
    for (int i = 0; i < 8; i++) t.insert(vals[i]);

    printf("Initial size=%d height=%d min=%d max=%d\n",
           t.getSize(), t.height(), t.minimum(), t.maximum());
    printf("Inorder:     "); printInorder(t.rootPtr()); printf("\n");
    printf("Level order: "); printLevel(t.rootPtr());   printf("\n");

    int probes = 0;
    int found = t.searchProbes(29, probes);
    printf("search(29): found=%d probes=%d\n", found, probes);
    found = t.searchProbes(52, probes);
    printf("search(52): found=%d probes=%d\n", found, probes);

    t.remove(84);   // Case 1: leaf
    t.remove(80);   // Case 2: one child
    t.insert(60);
    t.insert(55);
    t.remove(50);   // Case 3: two children (root replaced by 55)
    printf("After removes (84, 80, 50): root=%d size=%d\n",
           t.rootPtr()->item, t.getSize());
    printf("Inorder:     "); printInorder(t.rootPtr()); printf("\n");
    return 0;
}
