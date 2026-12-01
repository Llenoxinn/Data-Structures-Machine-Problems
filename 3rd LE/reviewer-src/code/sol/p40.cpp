// Longest consecutive sequence in O(n) average time via HashTable ADT,
// plus non-destructive O(h) contiguous-range check via BST ADT.
int longestConsecutiveSequence(int a[], int n) {
    if (n == 0) return 0;
    ChainingHashTable set(211);
    for (int i = 0; i < n; i++) set.insert(a[i]);

    int best = 0;
    for (int i = 0; i < n; i++) {
        if (!set.search(a[i] - 1)) { // start of a maximal run
            int cur = a[i];
            int len = 1;
            while (set.search(cur + 1)) {
                cur++;
                len++;
            }
            if (len > best) best = len;
        }
    }
    return best;
}

bool isContiguousRange(BST &t) {
    if (t.getSize() <= 1) return true;
    long long span = (long long)t.maximum() - (long long)t.minimum();
    return span == (long long)t.getSize() - 1;
}
