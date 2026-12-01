/* Test helpers (not shown in the book). */
#ifndef THIRD_LE_TESTUTIL_H
#define THIRD_LE_TESTUTIL_H

unsigned int g_seed = 12345u;

int rnd(int m) {
    g_seed = g_seed * 1103515245u + 12345u;
    return (int)((g_seed >> 16) % (unsigned)m);
}

void swapInt(int &a, int &b) {
    int t = a;
    a = b;
    b = t;
}

int isSortedAsc(int a[], int n) {
    for (int i = 1; i < n; i++) {
        if (a[i - 1] > a[i]) return 0;
    }
    return 1;
}

int isSortedDesc(int a[], int n) {
    for (int i = 1; i < n; i++) {
        if (a[i - 1] < a[i]) return 0;
    }
    return 1;
}

int arraysEqual(int a[], int b[], int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) return 0;
    }
    return 1;
}

void insertionSortAsc(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

void shuffleArr(int a[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rnd(i + 1);
        swapInt(a[i], a[j]);
    }
}

#endif
