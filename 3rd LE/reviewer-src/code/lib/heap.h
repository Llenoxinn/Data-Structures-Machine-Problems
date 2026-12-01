#ifndef THIRD_LE_HEAP_H
#define THIRD_LE_HEAP_H

class MinHeap {
private:
    int items[1025];
    int size;

    void heapifyUp(int curr) {
        int x = items[curr];
        while (curr / 2 > 0 && x < items[curr / 2]) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void heapifyDown(int curr) {
        int x = items[curr];
        while (curr * 2 <= size) {
            int s = curr * 2;
            if (s + 1 <= size && items[s + 1] < items[s]) {
                s++;
            }
            if (items[s] < x) {
                items[curr] = items[s];
                curr = s;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    MinHeap() {
        size = 0;
        items[0] = 0;
    }

    bool insert(int x) {
        if (size >= 1024) return false;
        items[++size] = x;
        heapifyUp(size);
        return true;
    }

    int getMin() const {
        if (size == 0) return INT_MIN;
        return items[1];
    }

    int extractMin() {
        if (size == 0) return INT_MIN;
        int minVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) heapifyDown(1);
        return minVal;
    }

    bool remove() {
        if (size == 0) return false;
        extractMin();
        return true;
    }

    bool decreaseKey(int i, int newVal) {
        if (i < 1 || i > size || newVal > items[i]) return false;
        items[i] = newVal;
        heapifyUp(i);
        return true;
    }

    void buildHeap(int arr[], int n) {
        if (n > 1024) n = 1024;
        if (n < 0) n = 0;
        size = n;
        for (int i = 0; i < n; i++) items[i + 1] = arr[i];
        for (int i = size / 2; i >= 1; i--) heapifyDown(i);
    }

    bool isEmpty() const { return size == 0; }
    int getSize() const { return size; }
    int keyAt(int i) const { return items[i]; }

    bool isValid() const {
        for (int i = 1; i <= size / 2; i++) {
            int l = 2 * i;
            int r = 2 * i + 1;
            if (l <= size && items[i] > items[l]) return false;
            if (r <= size && items[i] > items[r]) return false;
        }
        return true;
    }
};

class MaxHeap {
private:
    int items[1025];
    int size;

    void heapifyUp(int curr) {
        int x = items[curr];
        while (curr / 2 > 0 && x > items[curr / 2]) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void heapifyDown(int curr) {
        int x = items[curr];
        while (curr * 2 <= size) {
            int s = curr * 2;
            if (s + 1 <= size && items[s + 1] > items[s]) {
                s++;
            }
            if (items[s] > x) {
                items[curr] = items[s];
                curr = s;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    MaxHeap() {
        size = 0;
        items[0] = 0;
    }

    bool insert(int x) {
        if (size >= 1024) return false;
        items[++size] = x;
        heapifyUp(size);
        return true;
    }

    int getMax() const {
        if (size == 0) return INT_MIN;
        return items[1];
    }

    int extractMax() {
        if (size == 0) return INT_MIN;
        int maxVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) heapifyDown(1);
        return maxVal;
    }

    bool remove() {
        if (size == 0) return false;
        extractMax();
        return true;
    }

    bool increaseKey(int i, int newVal) {
        if (i < 1 || i > size || newVal < items[i]) return false;
        items[i] = newVal;
        heapifyUp(i);
        return true;
    }

    void buildHeap(int arr[], int n) {
        if (n > 1024) n = 1024;
        if (n < 0) n = 0;
        size = n;
        for (int i = 0; i < n; i++) items[i + 1] = arr[i];
        for (int i = size / 2; i >= 1; i--) heapifyDown(i);
    }

    bool isEmpty() const { return size == 0; }
    int getSize() const { return size; }
    int keyAt(int i) const { return items[i]; }

    bool isValid() const {
        for (int i = 1; i <= size / 2; i++) {
            int l = 2 * i;
            int r = 2 * i + 1;
            if (l <= size && items[i] < items[l]) return false;
            if (r <= size && items[i] < items[r]) return false;
        }
        return true;
    }
};

#endif
