// libs: listings/hash_ops.cpp
int insertStrategy(int k[], int occ[], int cap, int x, int mode) {
    int h1 = hashModSafe(x, cap);
    int h2 = 7 - hashModSafe(x, 7);
    for (int i = 0; i < cap; i++) {
        int idx;
        if (mode == 0) idx = (h1 + i) % cap;
        else if (mode == 1) idx = (h1 + i * i) % cap;
        else idx = (h1 + i * h2) % cap;
        if (!occ[idx]) {
            k[idx] = x;
            occ[idx] = 1;
            return i + 1; // probes performed
        }
    }
    return -1;
}

int main() {
    int keys[] = {10, 21, 32, 43, 54, 65}; // all congruent to 10 mod 11!
    const char *names[3] = {"Linear   ", "Quadratic", "Double   "};
    for (int mode = 0; mode < 3; mode++) {
        int t[11] = {0}, occ[11] = {0}, total = 0;
        printf("%s:", names[mode]);
        for (int i = 0; i < 6; i++) {
            int p = insertStrategy(t, occ, 11, keys[i], mode);
            total += p;
            printf(" %d(%dp)", keys[i], p);
        }
        printf(" | total=%d\n", total);
    }
    return 0;
}
