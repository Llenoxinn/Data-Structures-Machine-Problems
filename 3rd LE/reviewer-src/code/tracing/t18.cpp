// libs: listings/heap_ops.cpp
void dump1(int a[], int sz) {
    for (int i = 1; i <= sz; i++) printf("%d ", a[i]);
    printf("(valid0=%d)\n", isMinHeapArray(a + 1, sz) ? 1 : 0);
}

int main() {
    int mp13a[] = {5, 10, 8, 15, 20, 9};
    int mp13b[] = {5, 14, 8, 11, 20, 9};
    printf("isMinHeap: a=%s b=%s\n",
           isMinHeapArray(mp13a, 6) ? "Yes" : "No",
           isMinHeapArray(mp13b, 6) ? "Yes" : "No");

    // Branch B has smaller values (3,4) than Branch A parent (20):
    int a[8] = {0, 1, 20, 2, 30, 40, 3, 4};
    int b[8] = {0, 1, 20, 2, 30, 40, 3, 4};
    int szA = 7, szB = 7;

    // Broken deleteAt(4): percolates down only
    a[4] = a[szA--];
    siftDownMin(a + 1, szA, 3);
    printf("down-only deleteAt(4): "); dump1(a, szA);

    // Correct deleteAt(4): percolates up if smaller than parent, else down
    b[4] = b[szB--];
    int cur = 4, val = b[4];
    if (cur > 1 && val < b[cur / 2]) {
        while (cur / 2 > 0 && val < b[cur / 2]) {
            b[cur] = b[cur / 2];
            cur /= 2;
        }
        b[cur] = val;
    } else {
        siftDownMin(b + 1, szB, cur - 1);
    }
    printf("fixed     deleteAt(4): "); dump1(b, szB);
    return 0;
}
