// TrackedMinHeap maintaining running sum and maxVal,
// plus MinMaxBag supporting O(log n) amortized popMin and popMax via lazy deletion.
class TrackedMinHeap {
private:
    static const int CAP = 1024;
    int items[1025];
    int size;
    long long totalSum;
    int maxVal;

    void up(int cur) {
        int x = items[cur];
        while (cur / 2 > 0 && x < items[cur / 2]) {
            items[cur] = items[cur / 2];
            cur /= 2;
        }
        items[cur] = x;
    }

    void down(int cur) {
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

    int recomputeMax() {
        int best = items[size / 2 + 1];
        for (int i = size / 2 + 2; i <= size; i++) {
            if (items[i] > best) best = items[i];
        }
        return best;
    }

public:
    TrackedMinHeap() : size(0), totalSum(0), maxVal(INT_MIN) { items[0] = 0; }

    bool insert(int x) {
        if (size >= CAP) return false;
        items[++size] = x;
        up(size);
        totalSum += x;
        if (size == 1 || x > maxVal) maxVal = x;
        return true;
    }

    int extractMin() {
        if (size == 0) return INT_MIN;
        int mn = items[1];
        items[1] = items[size--];
        totalSum -= mn;
        if (size == 0) {
            maxVal = INT_MIN;
        } else {
            down(1);
            if (mn == maxVal) maxVal = recomputeMax();
        }
        return mn;
    }

    int getMin() { return size == 0 ? INT_MIN : items[1]; }
    int getMax() { return size == 0 ? INT_MIN : maxVal; }
    long long getSum() { return totalSum; }
    int getSize() { return size; }
};

class MinMaxBag {
private:
    MinHeap minH;
    MaxHeap maxH;
    HashMap liveCounts;
    int totalCount;

    void cleanMin() {
        while (!minH.isEmpty() && liveCounts.get(minH.getMin()) == 0) {
            minH.extractMin();
        }
    }

    void cleanMax() {
        while (!maxH.isEmpty() && liveCounts.get(maxH.getMax()) == 0) {
            maxH.extractMax();
        }
    }

public:
    MinMaxBag() : totalCount(0) {}

    void insert(int x) {
        liveCounts.put(x, liveCounts.get(x) + 1);
        minH.insert(x);
        maxH.insert(x);
        totalCount++;
    }

    int getMin() {
        cleanMin();
        return minH.isEmpty() ? INT_MIN : minH.getMin();
    }

    int getMax() {
        cleanMax();
        return maxH.isEmpty() ? INT_MIN : maxH.getMax();
    }

    int popMin() {
        cleanMin();
        if (minH.isEmpty()) return INT_MIN;
        int v = minH.extractMin();
        liveCounts.put(v, liveCounts.get(v) - 1);
        totalCount--;
        return v;
    }

    int popMax() {
        cleanMax();
        if (maxH.isEmpty()) return INT_MIN;
        int v = maxH.extractMax();
        liveCounts.put(v, liveCounts.get(v) - 1);
        totalCount--;
        return v;
    }

    int size() { return totalCount; }
};
