// libs: lib/hashtable.h
void dumpLen(const char *tag, ChainingHashTable &ht) {
    printf("%s cap=%d size=%d lens:", tag, ht.capacity(), ht.getSize());
    for (int i = 0; i < ht.capacity(); i++) printf(" %d", ht.bucketLength(i));
    printf("\n");
}

int main() {
    int keys[] = {10, 15, 20, 25, 30, 35, 12, 17};
    ChainingHashTable smallTab(5);
    for (int i = 0; i < 4; i++) smallTab.insert(keys[i]);
    dumpLen("before", smallTab); // 4/5 = 0.80 > 0.70

    // Rehash into next prime >= 2*5 -> 11
    ChainingHashTable bigTab(11);
    for (int i = 0; i < 4; i++) bigTab.insert(keys[i]);
    dumpLen("rehash", bigTab);

    for (int i = 4; i < 8; i++) {
        smallTab.insert(keys[i]);
        bigTab.insert(keys[i]);
    }
    dumpLen("no-reh", smallTab);
    dumpLen("post  ", bigTab);
    return 0;
}
