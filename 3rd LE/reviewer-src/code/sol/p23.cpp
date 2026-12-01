// 1-indexed UniqueMinHeap: insertNoDuplicates (O(n) time, O(1) space)
// plus O(n) Floyd buildHeap banning insert().
class UniqueMinHeap {
private:
    static const int CAP = 1024;
    int items[1025];
    int size;

    void siftUp(int cur) {
        int x = items[cur];
        while (cur / 2 > 0 && x < items[cur / 2]) {
            items[cur] = items[cur / 2];
            cur /= 2;
        }
        items[cur] = x;
    }

    void siftDown(int cur) {
        int x = items[cur];
        while (cur * 2 <= size) {
            int s = cur * 2;
            if (s + 1 <= size && items[s + 1] < items[s]) s++;
            if (items[s] < x) {
                items[cur] = items[s];
                cur = s;
            } else break;
        }
        items[cur] = x;
    }

public:
    UniqueMinHeap() : size(0) { items[0] = 0; }

    bool insertNoDuplicates(int x) {
        if (size >= CAP) return false;
        for (int i = 1; i <= size; i++) {
            if (items[i] == x) return false;
        }
        items[++size] = x;
        siftUp(size);
        return true;
    }

    // Bottom-up Floyd buildHeap without calling insert().
    void floydBuildMinHeap(int arr[], int n) {
        if (n > CAP) n = CAP;
        if (n < 0) n = 0;
        size = n;
        for (int i = 0; i < n; i++) items[i + 1] = arr[i];
        for (int i = size / 2; i >= 1; i--) siftDown(i);
    }

    bool isValidMinHeap() {
        for (int i = 1; i <= size / 2; i++) {
            int l = 2 * i, r = 2 * i + 1;
            if (l <= size && items[i] > items[l]) return false;
            if (r <= size && items[i] > items[r]) return false;
        }
        return true;
    }

    int extractMin() {
        if (size == 0) return INT_MIN;
        int mn = items[1];
        items[1] = items[size--];
        if (size > 0) siftDown(1);
        return mn;
    }

    int getSize() { return size; }
    int keyAt(int i) { return items[i]; }
};
