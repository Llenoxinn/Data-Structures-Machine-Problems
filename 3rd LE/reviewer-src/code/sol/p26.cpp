// In-place 0-indexed Heapsort (ascending and descending) and O(n) Min-to-Max conversion.
void p26SiftMax(int a[], int n, int idx) {
    int val = a[idx];
    while (2 * idx + 1 < n) {
        int c = 2 * idx + 1;
        if (c + 1 < n && a[c + 1] > a[c]) c++;
        if (a[c] > val) {
            a[idx] = a[c];
            idx = c;
        } else break;
    }
    a[idx] = val;
}

void p26SiftMin(int a[], int n, int idx) {
    int val = a[idx];
    while (2 * idx + 1 < n) {
        int c = 2 * idx + 1;
        if (c + 1 < n && a[c + 1] < a[c]) c++;
        if (a[c] < val) {
            a[idx] = a[c];
            idx = c;
        } else break;
    }
    a[idx] = val;
}

void heapSortAscending(int a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) p26SiftMax(a, n, i);
    for (int end = n - 1; end > 0; end--) {
        int tmp = a[0];
        a[0] = a[end];
        a[end] = tmp;
        p26SiftMax(a, end, 0);
    }
}

void heapSortDescending(int a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) p26SiftMin(a, n, i);
    for (int end = n - 1; end > 0; end--) {
        int tmp = a[0];
        a[0] = a[end];
        a[end] = tmp;
        p26SiftMin(a, end, 0);
    }
}

void convertMinToMaxHeap(int a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        p26SiftMax(a, n, i);
    }
}
