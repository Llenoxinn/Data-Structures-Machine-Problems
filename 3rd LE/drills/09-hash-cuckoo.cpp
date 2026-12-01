#include <cassert>
#include <iostream>

using namespace std;

// Two-table Cuckoo Hashing guaranteeing O(1) worst-case lookup (<= 2 probes).
class CuckooHash {
private:
    static const int CAP = 31;
    int t1[CAP], t2[CAP];
    bool occ1[CAP], occ2[CAP];

    int h1(int x) { int r = x % CAP; return (r < 0) ? r + CAP : r; }
    int h2(int x) { int r = ((x * 2654435761LL) >> 4) % CAP; return (r < 0) ? r + CAP : r; }

public:
    CuckooHash() {
        for (int i = 0; i < CAP; i++) {
            t1[i] = t2[i] = 0;
            occ1[i] = occ2[i] = false;
        }
    }

    bool search(int x) {
        int i1 = h1(x);
        if (occ1[i1] && t1[i1] == x) return true;
        int i2 = h2(x);
        return occ2[i2] && t2[i2] == x;
    }

    bool insert(int x) {
        if (search(x)) return false;
        int cur = x;
        for (int kick = 0; kick < 2 * CAP; kick++) {
            int p1 = h1(cur);
            if (!occ1[p1]) { t1[p1] = cur; occ1[p1] = true; return true; }
            int tmp = t1[p1]; t1[p1] = cur; cur = tmp;

            int p2 = h2(cur);
            if (!occ2[p2]) { t2[p2] = cur; occ2[p2] = true; return true; }
            tmp = t2[p2]; t2[p2] = cur; cur = tmp;
        }
        return false; // cycle detected
    }

    bool remove(int x) {
        int p1 = h1(x);
        if (occ1[p1] && t1[p1] == x) { occ1[p1] = false; return true; }
        int p2 = h2(x);
        if (occ2[p2] && t2[p2] == x) { occ2[p2] = false; return true; }
        return false;
    }
};

int main() {
    CuckooHash ch;
    for (int i = 1; i <= 20; i++) assert(ch.insert(i * 17));
    assert(!ch.insert(17));
    for (int i = 1; i <= 20; i++) assert(ch.search(i * 17));
    assert(ch.remove(5 * 17));
    assert(!ch.search(5 * 17));
    cout << "09-hash-cuckoo passed\n";
    return 0;
}
