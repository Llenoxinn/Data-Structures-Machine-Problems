// libs: lib/heap.h listings/heap_ops.cpp
void showHeap1Based(MinHeap &h) {
    printf("[");
    for (int i = 1; i <= h.getSize(); i++) {
        printf("%s%d", (i == 1 ? "" : " "), h.keyAt(i));
    }
    printf("]\n");
}

int main() {
    MinHeap h;
    int seq[] = {15, 30, 5, 2, 4, 20, 10, 33, 1};
    for (int i = 0; i < 9; i++) {
        h.insert(seq[i]);
        printf("insert %2d -> ", seq[i]);
        showHeap1Based(h);
    }

    for (int step = 1; step <= 4; step++) {
        int m = h.extractMin();
        printf("extract %d = %2d -> ", step, m);
        showHeap1Based(h);
    }

    int arr[] = {15, 30, 5, 2, 4, 20, 10, 33, 1};
    heapSortAsc(arr, 9);
    printf("heapsort asc:  ");
    for (int i = 0; i < 9; i++) printf("%d ", arr[i]);
    printf("\n");

    heapSortDesc(arr, 9);
    printf("heapsort desc: ");
    for (int i = 0; i < 9; i++) printf("%d ", arr[i]);
    printf("\n");
    return 0;
}
