// libs: lib/bst.h
void dumpInOrder(BSTNode *r) {
    if (r == NULL) return;
    dumpInOrder(r->left);
    printf("%d ", r->item);
    dumpInOrder(r->right);
}

int main() {
    BST balanced, skewed;
    int balOrder[] = {50, 25, 80, 10, 36, 84, 91};
    int srtOrder[] = {10, 25, 36, 50, 80, 84, 91};

    for (int i = 0; i < 7; i++) {
        balanced.insert(balOrder[i]);
        skewed.insert(srtOrder[i]);
    }

    printf("bal inorder: "); dumpInOrder(balanced.rootPtr()); printf("\n");
    printf("skw inorder: "); dumpInOrder(skewed.rootPtr());   printf("\n");

    int p1 = 0, p2 = 0, p3 = 0, p4 = 0;
    balanced.searchProbes(91, p1);
    skewed.searchProbes(91, p2);
    balanced.searchProbes(10, p3);
    skewed.searchProbes(10, p4);
    printf("bal h=%d probes(91)=%d probes(10)=%d\n", balanced.height(), p1, p3);
    printf("skw h=%d probes(91)=%d probes(10)=%d\n", skewed.height(), p2, p4);
    return 0;
}
