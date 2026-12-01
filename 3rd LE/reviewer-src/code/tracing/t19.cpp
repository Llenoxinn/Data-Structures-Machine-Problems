// libs: listings/heap_ops.cpp
void showArr0(const char *tag, int a[], int n) {
    printf("%s", tag);
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

int main() {
    int a[6] = {4, 10, 3, 5, 1, 8};
    floydBuildMaxHeap(a, 6);
    showArr0("maxHeap: ", a, 6);

    for (int end = 5; end > 0; end--) {
        int t = a[0];
        a[0] = a[end];
        a[end] = t;
        siftDownMax(a, end, 0);
        printf("swap end=%d: ", end);
        showArr0("", a, 6);
    }

    int d[6] = {4, 10, 3, 5, 1, 8};
    heapSortDesc(d, 6);
    showArr0("desc:    ", d, 6);
    return 0;
}
