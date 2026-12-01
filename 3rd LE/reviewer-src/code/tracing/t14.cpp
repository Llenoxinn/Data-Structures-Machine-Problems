// libs: lib/splay.h
void dumpPreSp(SplayNode *n) {
    if (n == NULL) return;
    printf("%d ", n->item);
    dumpPreSp(n->left);
    dumpPreSp(n->right);
}

int main() {
    SplayTree t;
    int vals[] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++) t.insert(vals[i]);
    printf("after inserts 10..50: root=%d pre: ", t.rootPtr()->item);
    dumpPreSp(t.rootPtr()); printf("\n");

    // Access 10 (zig-zig to root)
    bool f1 = t.access(10);
    printf("access(10) found=%d root=%d pre: ", f1 ? 1 : 0, t.rootPtr()->item);
    dumpPreSp(t.rootPtr()); printf("\n");

    // Access 35 (missing! splays last visited non-null node)
    bool f2 = t.access(35);
    printf("access(35) found=%d root=%d pre: ", f2 ? 1 : 0, t.rootPtr()->item);
    dumpPreSp(t.rootPtr()); printf("\n");
    return 0;
}
