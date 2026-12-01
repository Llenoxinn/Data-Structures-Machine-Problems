#include <cassert>
#include <iostream>

using namespace std;

// Robin Hood closed hashing with rich-steals-from-poor swaps and backward-shift delete.
class RobinHoodTable {
private:
    static const int CAP = 31;
    int keys[CAP];
    int psl[CAP]; // probe sequence length (+1 when occupied, 0 when empty)

    int hashIdx(int k) {
        int r = k % CAP;
        return (r < 0) ? r + CAP : r;
    }

public:
    RobinHoodTable() {
        for (int i = 0; i < CAP; i++) { keys[i] = 0; psl[i] = 0; }
    }

    bool insert(int k) {
        int idx = hashIdx(k);
        int dist = 1;
        while (true) {
            if (psl[idx] == 0) {
                keys[idx] = k;
                psl[idx] = dist;
                return true;
            }
            if (keys[idx] == k) return false;
            if (psl[idx] < dist) {
                int tk = keys[idx]; keys[idx] = k; k = tk;
                int td = psl[idx];  psl[idx] = dist; dist = td;
            }
            idx = (idx + 1) % CAP;
            dist++;
        }
    }

    bool search(int k) {
        int idx = hashIdx(k);
        int dist = 1;
        while (psl[idx] != 0 && dist <= psl[idx]) {
            if (keys[idx] == k) return true;
            idx = (idx + 1) % CAP;
            dist++;
        }
        return false;
    }

    bool remove(int k) {
        int idx = hashIdx(k);
        int dist = 1;
        while (psl[idx] != 0 && dist <= psl[idx]) {
            if (keys[idx] == k) {
                int next = (idx + 1) % CAP;
                while (psl[next] > 1) {
                    keys[idx] = keys[next];
                    psl[idx] = psl[next] - 1;
                    idx = next;
                    next = (next + 1) % CAP;
                }
                psl[idx] = 0;
                return true;
            }
            idx = (idx + 1) % CAP;
            dist++;
        }
        return false;
    }
};

int main() {
    RobinHoodTable rh;
    for (int i = 0; i < 20; i++) assert(rh.insert(i * 31 + 7));
    assert(!rh.insert(7));
    for (int i = 0; i < 20; i++) assert(rh.search(i * 31 + 7));
    for (int i = 0; i < 10; i++) assert(rh.remove(i * 31 + 7));
    for (int i = 0; i < 10; i++) assert(!rh.search(i * 31 + 7));
    for (int i = 10; i < 20; i++) assert(rh.search(i * 31 + 7));
    cout << "08-hash-robin-hood passed\n";
    return 0;
}
