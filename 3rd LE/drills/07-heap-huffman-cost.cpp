#include <cassert>
#include <iostream>

using namespace std;

// Optimal Huffman prefix-code cost (weighted external path length) via custom 1-indexed Min-Heap.
class HuffmanMinHeap {
private:
    long long items[256];
    int size;

    void up(int i) {
        long long x = items[i];
        while (i / 2 > 0 && x < items[i / 2]) {
            items[i] = items[i / 2];
            i /= 2;
        }
        items[i] = x;
    }

    void down(int i) {
        long long x = items[i];
        while (i * 2 <= size) {
            int s = i * 2;
            if (s + 1 <= size && items[s + 1] < items[s]) s++;
            if (items[s] < x) {
                items[i] = items[s];
                i = s;
            } else break;
        }
        items[i] = x;
    }

public:
    HuffmanMinHeap() : size(0) { items[0] = 0; }
    void push(long long x) { items[++size] = x; up(size); }
    long long pop() {
        long long top = items[1];
        items[1] = items[size--];
        if (size > 0) down(1);
        return top;
    }
    int getSize() { return size; }
};

long long huffmanTotalBits(int freq[], int n) {
    if (n <= 0) return 0;
    if (n == 1) return freq[0];
    HuffmanMinHeap h;
    for (int i = 0; i < n; i++) h.push(freq[i]);
    long long bits = 0;
    while (h.getSize() > 1) {
        long long a = h.pop();
        long long b = h.pop();
        bits += (a + b);
        h.push(a + b);
    }
    return bits;
}

int main() {
    int freq[] = {5, 9, 12, 13, 16, 45};
    // Classic CLRS Huffman tree weighted path sum = 224 bits
    assert(huffmanTotalBits(freq, 6) == 224);
    cout << "07-heap-huffman-cost passed\n";
    return 0;
}
