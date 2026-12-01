// Part 2 Black-Box Heap ADT: k-sorted array in O(n log k)
// and running median stream with MaxHeap (lower half) + MinHeap (upper half).
void sortNearlySorted(int a[], int n, int k) {
    if (n <= 1 || k <= 0) return;
    MinHeap h;
    int firstCount = (k + 1 < n) ? (k + 1) : n;
    for (int i = 0; i < firstCount; i++) h.insert(a[i]);

    int w = 0;
    for (int i = firstCount; i < n; i++) {
        a[w++] = h.extractMin();
        h.insert(a[i]);
    }
    while (!h.isEmpty()) {
        a[w++] = h.extractMin();
    }
}

class StreamMedian {
private:
    MaxHeap lower; // max <= upper.getMin(); invariant: lower.size == upper.size or +1
    MinHeap upper;

public:
    void addNumber(int x) {
        if (lower.isEmpty() || x <= lower.getMax()) lower.insert(x);
        else upper.insert(x);

        if (lower.getSize() > upper.getSize() + 1) {
            upper.insert(lower.extractMax());
        } else if (upper.getSize() > lower.getSize()) {
            lower.insert(upper.extractMin());
        }
    }

    double getMedian() {
        if (lower.isEmpty()) return 0.0;
        if (lower.getSize() > upper.getSize()) return (double)lower.getMax();
        return ((double)lower.getMax() + (double)upper.getMin()) / 2.0;
    }

    int count() { return lower.getSize() + upper.getSize(); }
};
