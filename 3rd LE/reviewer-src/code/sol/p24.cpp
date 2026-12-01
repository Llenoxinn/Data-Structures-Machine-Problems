// Arbitrary-index deleteAt and changeKey in O(log n) time, O(1) space,
// without calling remove() / extractMin() / decreaseKey().
class FlexibleMinHeap {
private:
    static const int CAP = 1024;
    int items[1025];
    int size;

    void fixUp(int cur) {
        int x = items[cur];
        while (cur / 2 > 0 && x < items[cur / 2]) {
            items[cur] = items[cur / 2];
            cur /= 2;
        }
        items[cur] = x;
    }

    void fixDown(int cur) {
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
    FlexibleMinHeap() : size(0) { items[0] = 0; }

    bool insert(int x) {
        if (size >= CAP) return false;
        items[++size] = x;
        fixUp(size);
        return true;
    }

    bool deleteAt(int idx) {
        if (idx < 1 || idx > size) return false;
        items[idx] = items[size--];
        if (idx <= size) {
            if (idx > 1 && items[idx] < items[idx / 2]) fixUp(idx);
            else fixDown(idx);
        }
        return true;
    }

    bool changeKey(int idx, int newVal) {
        if (idx < 1 || idx > size) return false;
        int oldVal = items[idx];
        items[idx] = newVal;
        if (newVal < oldVal) fixUp(idx);
        else if (newVal > oldVal) fixDown(idx);
        return true;
    }

    int getMin() { return size == 0 ? INT_MIN : items[1]; }
    int getSize() { return size; }
    int keyAt(int i) { return items[i]; }

    bool isValid() {
        for (int i = 1; i <= size / 2; i++) {
            int l = 2 * i, r = 2 * i + 1;
            if (l <= size && items[i] > items[l]) return false;
            if (r <= size && items[i] > items[r]) return false;
        }
        return true;
    }
};
