// Top-k frequent elements combining HashMap + custom size-k Min-Heap.
struct FreqPair {
    int key;
    int freq;
};

bool fpHigher(FreqPair a, FreqPair b) {
    if (a.freq != b.freq) return a.freq < b.freq; // min-heap by freq
    return a.key < b.key;
}

void fpHeapUp(FreqPair h[], int cur) {
    FreqPair x = h[cur];
    while (cur / 2 > 0 && fpHigher(x, h[cur / 2])) {
        h[cur] = h[cur / 2];
        cur /= 2;
    }
    h[cur] = x;
}

void fpHeapDown(FreqPair h[], int sz, int cur) {
    FreqPair x = h[cur];
    while (cur * 2 <= sz) {
        int s = cur * 2;
        if (s + 1 <= sz && fpHigher(h[s + 1], h[s])) s++;
        if (fpHigher(h[s], x)) {
            h[cur] = h[s];
            cur = s;
        } else break;
    }
    h[cur] = x;
}

int topKFrequent(int a[], int n, int k, int out[]) {
    if (n <= 0 || k <= 0) return 0;
    HashMap counts;
    int *uniq = new int[n];
    int uCount = 0;
    for (int i = 0; i < n; i++) {
        if (!counts.containsKey(a[i])) uniq[uCount++] = a[i];
        counts.put(a[i], counts.get(a[i]) + 1);
    }

    int cap = (k < uCount) ? k : uCount;
    FreqPair *heap = new FreqPair[cap + 2];
    int hSize = 0;

    for (int i = 0; i < uCount; i++) {
        FreqPair fp;
        fp.key = uniq[i];
        fp.freq = counts.get(uniq[i]);
        if (hSize < cap) {
            heap[++hSize] = fp;
            fpHeapUp(heap, hSize);
        } else if (fp.freq > heap[1].freq || (fp.freq == heap[1].freq && fp.key > heap[1].key)) {
            heap[1] = fp;
            fpHeapDown(heap, hSize, 1);
        }
    }

    int written = hSize;
    for (int i = written - 1; i >= 0; i--) {
        out[i] = heap[1].key;
        heap[1] = heap[hSize--];
        if (hSize > 0) fpHeapDown(heap, hSize, 1);
    }

    delete[] heap;
    delete[] uniq;
    return written;
}
