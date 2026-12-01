int hashModSafe(int x, int cap) {
    return ((x % cap) + cap) % cap;
}

int lpProbeInsert(int keys[], int state[], int cap, int x) {
    int h = hashModSafe(x, cap);
    int firstTombstone = -1;
    for (int step = 0; step < cap; step++) {
        int idx = (h + step) % cap;
        if (state[idx] == 1 && keys[idx] == x) return 0; // duplicate
        if (state[idx] == 2 && firstTombstone == -1) firstTombstone = idx;
        if (state[idx] == 0) {
            int pos = (firstTombstone != -1) ? firstTombstone : idx;
            keys[pos] = x;
            state[pos] = 1;
            return 1;
        }
    }
    if (firstTombstone != -1) {
        keys[firstTombstone] = x;
        state[firstTombstone] = 1;
        return 1;
    }
    return 0;
}

int lpProbeSearch(int keys[], int state[], int cap, int x) {
    int h = hashModSafe(x, cap);
    for (int step = 0; step < cap; step++) {
        int idx = (h + step) % cap;
        if (state[idx] == 0) return -1;
        if (state[idx] == 1 && keys[idx] == x) return idx;
    }
    return -1;
}

int lpRemoveTombstone(int keys[], int state[], int cap, int x) {
    int idx = lpProbeSearch(keys, state, cap, x);
    if (idx == -1) return 0;
    state[idx] = 2; // DELETED tombstone
    return 1;
}

// Backward-shift deletion (state uses only 0=EMPTY and 1=OCCUPIED)
int lpRemoveShift(int keys[], int state[], int cap, int x) {
    int idx = lpProbeSearch(keys, state, cap, x);
    if (idx == -1) return 0;
    int hole = idx;
    int cur = (hole + 1) % cap;
    while (state[cur] == 1 && cur != idx) {
        int home = hashModSafe(keys[cur], cap);
        int distCur = (cur - home + cap) % cap;
        int distHole = (hole - home + cap) % cap;
        if (distHole < distCur) {
            keys[hole] = keys[cur];
            hole = cur;
        }
        cur = (cur + 1) % cap;
    }
    state[hole] = 0;
    return 1;
}

int doubleHashIndex(int x, int step, int cap, int primeR) {
    int h1 = hashModSafe(x, cap);
    int h2 = primeR - (hashModSafe(x, primeR));
    return (h1 + step * h2) % cap;
}
