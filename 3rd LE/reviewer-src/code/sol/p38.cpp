// K-way merge of k sorted arrays using a custom tuple Min-Heap in O(N log k).
struct KMergeNode {
    int val;
    int arrIdx;
    int elemIdx;
};

void kmHeapUp(KMergeNode h[], int cur) {
    KMergeNode x = h[cur];
    while (cur / 2 > 0 && x.val < h[cur / 2].val) {
        h[cur] = h[cur / 2];
        cur /= 2;
    }
    h[cur] = x;
}

void kmHeapDown(KMergeNode h[], int sz, int cur) {
    KMergeNode x = h[cur];
    while (cur * 2 <= sz) {
        int s = cur * 2;
        if (s + 1 <= sz && h[s + 1].val < h[s].val) s++;
        if (h[s].val < x.val) {
            h[cur] = h[s];
            cur = s;
        } else break;
    }
    h[cur] = x;
}

int mergeKSortedArrays(int arrays[][64], int sizes[], int k, int out[]) {
    if (k <= 0) return 0;
    KMergeNode *heap = new KMergeNode[k + 2];
    int hSize = 0;

    for (int i = 0; i < k; i++) {
        if (sizes[i] > 0) {
            KMergeNode node;
            node.val = arrays[i][0];
            node.arrIdx = i;
            node.elemIdx = 0;
            heap[++hSize] = node;
            kmHeapUp(heap, hSize);
        }
    }

    int total = 0;
    while (hSize > 0) {
        KMergeNode top = heap[1];
        out[total++] = top.val;
        int nxt = top.elemIdx + 1;
        if (nxt < sizes[top.arrIdx]) {
            heap[1].val = arrays[top.arrIdx][nxt];
            heap[1].elemIdx = nxt;
            kmHeapDown(heap, hSize, 1);
        } else {
            heap[1] = heap[hSize--];
            if (hSize > 0) kmHeapDown(heap, hSize, 1);
        }
    }

    delete[] heap;
    return total;
}
