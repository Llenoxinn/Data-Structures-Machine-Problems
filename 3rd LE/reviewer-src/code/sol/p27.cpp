// Part 2 Black-Box Heap ADT applications (MinHeap public methods only).
int kthSmallestPreserve(MinHeap &h, int k) {
    if (k < 1 || k > h.getSize()) return INT_MIN;
    MinHeap temp;
    int ans = INT_MIN;
    for (int step = 1; step <= k; step++) {
        ans = h.extractMin();
        temp.insert(ans);
    }
    while (!temp.isEmpty()) {
        h.insert(temp.extractMin());
    }
    return ans;
}

void removeHeapDuplicates(MinHeap &h) {
    if (h.isEmpty()) return;
    MinHeap uniq;
    int prev = h.extractMin();
    uniq.insert(prev);
    while (!h.isEmpty()) {
        int cur = h.extractMin();
        if (cur != prev) {
            uniq.insert(cur);
            prev = cur;
        }
    }
    while (!uniq.isEmpty()) {
        h.insert(uniq.extractMin());
    }
}

long long minCostConnectRopes(int ropes[], int n) {
    if (n <= 1) return 0;
    MinHeap h;
    for (int i = 0; i < n; i++) h.insert(ropes[i]);
    long long totalCost = 0;
    while (h.getSize() > 1) {
        int a = h.extractMin();
        int b = h.extractMin();
        int merged = a + b;
        totalCost += merged;
        h.insert(merged);
    }
    return totalCost;
}
