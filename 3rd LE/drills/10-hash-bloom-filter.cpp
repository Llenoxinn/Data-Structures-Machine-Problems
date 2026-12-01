#include <cassert>
#include <iostream>

using namespace std;

// Bit-array Bloom Filter using double hashing (0 false negatives guaranteed).
class BloomFilter {
private:
    static const int BITS = 1024;
    static const int WORDS = BITS / 64;
    unsigned long long bits[WORDS];

    int h1(int x) {
        long long v = (long long)x * 2654435761LL;
        int r = (int)(v % BITS);
        return (r < 0) ? r + BITS : r;
    }

    int h2(int x) {
        long long v = (long long)x * 40503LL + 137LL;
        int r = (int)(v % (BITS - 1));
        if (r < 0) r += (BITS - 1);
        return r + 1;
    }

    void setBit(int b) { bits[b / 64] |= (1ULL << (b % 64)); }
    bool getBit(int b) { return (bits[b / 64] & (1ULL << (b % 64))) != 0; }

public:
    BloomFilter() {
        for (int i = 0; i < WORDS; i++) bits[i] = 0ULL;
    }

    void add(int x) {
        int a = h1(x), b = h2(x);
        for (int k = 0; k < 4; k++) setBit((a + k * b) % BITS);
    }

    bool possiblyContains(int x) {
        int a = h1(x), b = h2(x);
        for (int k = 0; k < 4; k++) {
            if (!getBit((a + k * b) % BITS)) return false;
        }
        return true;
    }
};

int main() {
    BloomFilter bf;
    for (int i = 0; i < 100; i += 2) bf.add(i);
    for (int i = 0; i < 100; i += 2) assert(bf.possiblyContains(i)); // zero false negatives

    int falsePos = 0;
    for (int i = 1; i < 100; i += 2) {
        if (bf.possiblyContains(i)) falsePos++;
    }
    assert(falsePos < 10);
    cout << "10-hash-bloom-filter passed (FP=" << falsePos << "/50)\n";
    return 0;
}
