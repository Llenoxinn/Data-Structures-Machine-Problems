// Linear Probing with Backward-Shift Deletion (NO tombstones).
class ShiftProbeTable {
private:
    static const int MAXC = 128;
    int keys[MAXC];
    bool occ[MAXC];
    int cap;
    int size;

public:
    ShiftProbeTable(int c = 13) {
        cap = (c < 1) ? 1 : (c > MAXC ? MAXC : c);
        size = 0;
        for (int i = 0; i < cap; i++) {
            keys[i] = 0;
            occ[i] = false;
        }
    }

    bool insert(int x) {
        if (size >= cap) return false;
        int h = hashMod(x, cap);
        for (int step = 0; step < cap; step++) {
            int idx = (h + step) % cap;
            if (!occ[idx]) {
                keys[idx] = x;
                occ[idx] = true;
                size++;
                return true;
            }
            if (keys[idx] == x) return false;
        }
        return false;
    }

    bool search(int x) {
        int h = hashMod(x, cap);
        for (int step = 0; step < cap; step++) {
            int idx = (h + step) % cap;
            if (!occ[idx]) return false;
            if (keys[idx] == x) return true;
        }
        return false;
    }

    bool remove(int x) {
        int h = hashMod(x, cap);
        int idx = -1;
        for (int step = 0; step < cap; step++) {
            int pos = (h + step) % cap;
            if (!occ[pos]) return false;
            if (keys[pos] == x) {
                idx = pos;
                break;
            }
        }
        if (idx == -1) return false;

        int hole = idx;
        int cur = (hole + 1) % cap;
        while (occ[cur] && cur != idx) {
            int home = hashMod(keys[cur], cap);
            int distCur = (cur - home + cap) % cap;
            int distHole = (hole - home + cap) % cap;
            if (distHole < distCur) {
                keys[hole] = keys[cur];
                hole = cur;
            }
            cur = (cur + 1) % cap;
        }
        occ[hole] = false;
        size--;
        return true;
    }

    int getSize() { return size; }
    int capacity() { return cap; }
    bool slotOccupied(int i) { return occ[i]; }
};
