// libs:
int insHeap(int a[], int &sz, int x) {
    int cmp = 0;
    a[++sz] = x;
    int c = sz;
    while (c / 2 > 0) {
        cmp++;
        if (x < a[c / 2]) {
            a[c] = a[c / 2];
            c /= 2;
        } else break;
    }
    a[c] = x;
    return cmp;
}

int downHeap(int a[], int sz, int c) {
    int cmp = 0, x = a[c];
    while (c * 2 <= sz) {
        int s = c * 2;
        if (s + 1 <= sz) {
            cmp++;
            if (a[s + 1] < a[s]) s++;
        }
        cmp++;
        if (a[s] < x) {
            a[c] = a[s];
            c = s;
        } else break;
    }
    a[c] = x;
    return cmp;
}

int main() {
    int src[9] = {9, 5, 6, 2, 3, 7, 1, 4, 8};
    int hIns[10] = {0}, sz = 0, cmpIns = 0;
    for (int i = 0; i < 9; i++) cmpIns += insHeap(hIns, sz, src[i]);

    int hFl[10] = {0}, cmpFl = 0;
    for (int i = 0; i < 9; i++) hFl[i + 1] = src[i];
    for (int i = 9 / 2; i >= 1; i--) cmpFl += downHeap(hFl, 9, i);

    printf("top-down (cmp=%2d): ", cmpIns);
    for (int i = 1; i <= 9; i++) printf("%d ", hIns[i]);
    printf("\nfloyd    (cmp=%2d): ", cmpFl);
    for (int i = 1; i <= 9; i++) printf("%d ", hFl[i]);
    printf("\n");
    return 0;
}
