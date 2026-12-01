// Quadratic Probing (useDouble = false) & Double Hashing (useDouble = true)
// over prime capacity table (default cap = 11, primeR = 7).
class QuadDoubleTable {
private:
    static const int MAXC = 211;
    int keys[MAXC];
    int state[MAXC]; // 0 = EMPTY, 1 = OCCUPIED, 2 = DELETED
    int cap;
    int primeR;
    int size;
    bool useDouble;

    int stepOffset(int x) {
        if (!useDouble) return 0;
        return primeR - hashMod(x, primeR);
    }

    int probeAt(int x, int i) {
        int h1 = hashMod(x, cap);
        if (!useDouble) {
            long long off = (long long)i * i;
            return (int)((h1 + off) % cap);
        }
        long long h2 = stepOffset(x);
        return (int)((h1 + (long long)i * h2) % cap);
    }

public:
    QuadDoubleTable(int c = 11, int r = 7, bool dbl = false) {
        cap = (c < 3) ? 3 : (c > MAXC ? MAXC : c);
        primeR = (r >= 2 && r < cap) ? r : 2;
        useDouble = dbl;
        size = 0;
        for (int i = 0; i < cap; i++) {
            keys[i] = 0;
            state[i] = 0;
        }
    }

    bool searchProbes(int x, int &probes) {
        probes = 0;
        for (int i = 0; i < cap; i++) {
            int idx = probeAt(x, i);
            probes++;
            if (state[idx] == 0) return false;
            if (state[idx] == 1 && keys[idx] == x) return true;
        }
        return false;
    }

    bool search(int x) {
        int dummy = 0;
        return searchProbes(x, dummy);
    }

    bool insert(int x) {
        int firstDel = -1;
        for (int i = 0; i < cap; i++) {
            int idx = probeAt(x, i);
            if (state[idx] == 1) {
                if (keys[idx] == x) return false;
            } else if (state[idx] == 2) {
                if (firstDel == -1) firstDel = idx;
            } else {
                int target = (firstDel != -1) ? firstDel : idx;
                keys[target] = x;
                state[target] = 1;
                size++;
                return true;
            }
        }
        if (firstDel != -1) {
            keys[firstDel] = x;
            state[firstDel] = 1;
            size++;
            return true;
        }
        return false;
    }

    bool remove(int x) {
        for (int i = 0; i < cap; i++) {
            int idx = probeAt(x, i);
            if (state[idx] == 0) return false;
            if (state[idx] == 1 && keys[idx] == x) {
                state[idx] = 2;
                size--;
                return true;
            }
        }
        return false;
    }

    int getSize() { return size; }
    int capacity() { return cap; }
};
