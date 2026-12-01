// Two heaps inside ONE shared array without hard CAP/2 partitioning:
// heapIndex == 1: Min-Heap growing rightward from index 0
// heapIndex == 2: Max-Heap growing leftward from index CAP - 1
class DualHeap {
private:
    static const int CAP = 256;
    int items[CAP];
    int size1;
    int size2;

    int &at(int heapIndex, int k1Based) {
        return (heapIndex == 1) ? items[k1Based - 1] : items[CAP - k1Based];
    }

    bool higherPriority(int heapIndex, int a, int b) {
        return (heapIndex == 1) ? (a < b) : (a > b);
    }

    void siftUp(int heapIndex, int cur) {
        int val = at(heapIndex, cur);
        while (cur / 2 > 0 && higherPriority(heapIndex, val, at(heapIndex, cur / 2))) {
            at(heapIndex, cur) = at(heapIndex, cur / 2);
            cur /= 2;
        }
        at(heapIndex, cur) = val;
    }

    void siftDown(int heapIndex, int sz, int cur) {
        int val = at(heapIndex, cur);
        while (cur * 2 <= sz) {
            int s = cur * 2;
            if (s + 1 <= sz && higherPriority(heapIndex, at(heapIndex, s + 1), at(heapIndex, s))) {
                s++;
            }
            if (higherPriority(heapIndex, at(heapIndex, s), val)) {
                at(heapIndex, cur) = at(heapIndex, s);
                cur = s;
            } else break;
        }
        at(heapIndex, cur) = val;
    }

public:
    DualHeap() : size1(0), size2(0) {}

    bool insert(int heapIndex, int data) {
        if (heapIndex != 1 && heapIndex != 2) return false;
        if (size1 + size2 >= CAP) return false;
        if (heapIndex == 1) {
            size1++;
            at(1, size1) = data;
            siftUp(1, size1);
        } else {
            size2++;
            at(2, size2) = data;
            siftUp(2, size2);
        }
        return true;
    }

    int extract(int heapIndex) {
        if (heapIndex == 1) {
            if (size1 == 0) return INT_MIN;
            int top = at(1, 1);
            at(1, 1) = at(1, size1--);
            if (size1 > 0) siftDown(1, size1, 1);
            return top;
        }
        if (heapIndex == 2) {
            if (size2 == 0) return INT_MIN;
            int top = at(2, 1);
            at(2, 1) = at(2, size2--);
            if (size2 > 0) siftDown(2, size2, 1);
            return top;
        }
        return INT_MIN;
    }

    int getSize(int heapIndex) {
        if (heapIndex == 1) return size1;
        if (heapIndex == 2) return size2;
        return 0;
    }
};
