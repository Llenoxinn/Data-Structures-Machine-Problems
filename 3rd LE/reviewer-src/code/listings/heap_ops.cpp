bool isMinHeapArray(int a[], int n) {
    for (int i = 0; i <= (n / 2) - 1; i++) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < n && a[i] > a[left]) return false;
        if (right < n && a[i] > a[right]) return false;
    }
    return true;
}

void siftDownMax(int a[], int n, int idx) {
    int val = a[idx];
    while (2 * idx + 1 < n) {
        int child = 2 * idx + 1;
        if (child + 1 < n && a[child + 1] > a[child]) child++;
        if (a[child] > val) {
            a[idx] = a[child];
            idx = child;
        } else {
            break;
        }
    }
    a[idx] = val;
}

void siftDownMin(int a[], int n, int idx) {
    int val = a[idx];
    while (2 * idx + 1 < n) {
        int child = 2 * idx + 1;
        if (child + 1 < n && a[child + 1] < a[child]) child++;
        if (a[child] < val) {
            a[idx] = a[child];
            idx = child;
        } else {
            break;
        }
    }
    a[idx] = val;
}

void floydBuildMaxHeap(int a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        siftDownMax(a, n, i);
    }
}

void heapSortAsc(int a[], int n) {
    floydBuildMaxHeap(a, n);
    for (int end = n - 1; end > 0; end--) {
        int tmp = a[0];
        a[0] = a[end];
        a[end] = tmp;
        siftDownMax(a, end, 0);
    }
}

void heapSortDesc(int a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) siftDownMin(a, n, i);
    for (int end = n - 1; end > 0; end--) {
        int tmp = a[0];
        a[0] = a[end];
        a[end] = tmp;
        siftDownMin(a, end, 0);
    }
}
