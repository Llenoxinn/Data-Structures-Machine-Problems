// libs: lib/hashtable.h
int bstChainHeight(BSTNode *n) {
    if (n == NULL) return -1;
    int lh = bstChainHeight(n->left);
    int rh = bstChainHeight(n->right);
    return 1 + (lh > rh ? lh : rh);
}

int bstLookupProbes(BSTNode *r, int x) {
    int p = 0;
    while (r != NULL) {
        p++;
        if (x == r->item) return p;
        r = (x < r->item) ? r->left : r->right;
    }
    return p;
}

int main() {
    BSTHashTable ht;
    // Sorted multiples of 11 all land in bucket 0 -> right-skewed chain!
    int seq[] = {11, 22, 33, 44, 55, 14, 25};
    for (int i = 0; i < 7; i++) ht.insert(seq[i]);

    printf("bucket 0 height=%d (probes for 55: %d)\n",
           bstChainHeight(ht.bucketRoot(0)),
           bstLookupProbes(ht.bucketRoot(0), 55));
    printf("bucket 3 height=%d (probes for 25: %d)\n",
           bstChainHeight(ht.bucketRoot(3)),
           bstLookupProbes(ht.bucketRoot(3), 25));
    return 0;
}
