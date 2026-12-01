// libs: lib/bst.h
int main() {
    BST t;
    int vals[] = {50, 41, 80, 15, 44, 57, 99, 26, 46, 88, 19, 39, 82, 93, 27, 85};
    for (int i = 0; i < 16; i++) t.insert(vals[i]);

    int q[4] = {52, 85, 15, 99};
    for (int i = 0; i < 4; i++) {
        int probes = 0;
        int ok = t.searchProbes(q[i], probes);
        printf("query(%d): found=%d probes=%d\n", q[i], ok, probes);
    }
    printf("min=%d max=%d height=%d\n", t.minimum(), t.maximum(), t.height());
    return 0;
}
