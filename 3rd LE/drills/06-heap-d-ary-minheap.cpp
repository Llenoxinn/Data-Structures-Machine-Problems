#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

class DaryMinHeap {
private:
    int d;
    vector<int> a;

    void siftUp(int i) {
        int val = a[i];
        while (i > 0) {
            int p = (i - 1) / d;
            if (val < a[p]) {
                a[i] = a[p];
                i = p;
            } else break;
        }
        a[i] = val;
    }

    void siftDown(int i) {
        int n = (int)a.size();
        int val = a[i];
        while (d * i + 1 < n) {
            int bestChild = d * i + 1;
            int limit = d * i + d;
            if (limit >= n) limit = n - 1;
            for (int c = bestChild + 1; c <= limit; c++) {
                if (a[c] < a[bestChild]) bestChild = c;
            }
            if (a[bestChild] < val) {
                a[i] = a[bestChild];
                i = bestChild;
            } else break;
        }
        a[i] = val;
    }

public:
    DaryMinHeap(int branching) : d(branching < 2 ? 2 : branching) {}

    void insert(int x) {
        a.push_back(x);
        siftUp((int)a.size() - 1);
    }

    int extractMin() {
        assert(!a.empty());
        int mn = a[0];
        a[0] = a.back();
        a.pop_back();
        if (!a.empty()) siftDown(0);
        return mn;
    }

    bool isEmpty() { return a.empty(); }
};

int main() {
    DaryMinHeap h4(4);
    int vals[] = {42, 7, 19, 3, 28, 11, 5, 99, 1, 17, 8, 6};
    for (int v : vals) h4.insert(v);

    int prev = -1000;
    while (!h4.isEmpty()) {
        int cur = h4.extractMin();
        assert(cur >= prev);
        prev = cur;
    }
    cout << "06-heap-d-ary-minheap passed\n";
    return 0;
}
