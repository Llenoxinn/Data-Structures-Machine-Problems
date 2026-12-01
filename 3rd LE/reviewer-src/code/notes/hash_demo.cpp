// libs: lib/hashtable.h
void printBSTBucket(BSTNode *n) {
    if (n == NULL) return;
    printBSTBucket(n->left);
    printf("%d ", n->item);
    printBSTBucket(n->right);
}

int main() {
    LinearProbeTable lp(13);
    int keys[] = {39, 14, 54, 31, 30, 44, 6, 20, 112, 87, 62, 518, 77};
    for (int i = 0; i < 13; i++) lp.insert(keys[i]);
    printf("LinearProbe mod 13 (wrap-around):\n");
    for (int i = 0; i < lp.capacity(); i++) {
        printf("[%2d]=%3d%s", i, lp.slotKey(i), (i == 6 || i == 12) ? "\n" : " ");
    }

    BSTHashTable ht;
    int chainKeys[] = {39, 14, 54, 31, 30, 44, 6, 20, 112, 87, 62, 518, 77, -8};
    for (int i = 0; i < 14; i++) ht.insert(chainKeys[i]);
    printf("BSTHashTable mod 11 (size=%d):\n", ht.getSize());
    for (int b = 0; b < ht.capacity(); b++) {
        printf("bucket[%2d]: ", b);
        printBSTBucket(ht.bucketRoot(b));
        printf("\n");
    }
    return 0;
}
