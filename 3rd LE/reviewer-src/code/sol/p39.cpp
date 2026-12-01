// Convert a structurally complete BST into a Min-Heap in place (inorder -> preorder),
// plus O(n + m) merge of two 0-indexed Max-Heaps.
int p39Count(BSTNode *r) {
    if (r == NULL) return 0;
    return 1 + p39Count(r->left) + p39Count(r->right);
}

void p39InorderFill(BSTNode *r, int arr[], int &idx) {
    if (r == NULL) return;
    p39InorderFill(r->left, arr, idx);
    arr[idx++] = r->item;
    p39InorderFill(r->right, arr, idx);
}

void p39PreorderWrite(BSTNode *r, int arr[], int &idx) {
    if (r == NULL) return;
    r->item = arr[idx++];
    p39PreorderWrite(r->left, arr, idx);
    p39PreorderWrite(r->right, arr, idx);
}

void bstToMinHeapInPlace(BSTNode *root) {
    int n = p39Count(root);
    if (n <= 1) return;
    int *sorted = new int[n];
    int idx = 0;
    p39InorderFill(root, sorted, idx);
    idx = 0;
    p39PreorderWrite(root, sorted, idx);
    delete[] sorted;
}

void p39SiftMax(int a[], int n, int cur) {
    int val = a[cur];
    while (2 * cur + 1 < n) {
        int c = 2 * cur + 1;
        if (c + 1 < n && a[c + 1] > a[c]) c++;
        if (a[c] > val) {
            a[cur] = a[c];
            cur = c;
        } else break;
    }
    a[cur] = val;
}

int mergeTwoMaxHeaps(int a[], int n, int b[], int m, int out[]) {
    int total = n + m;
    for (int i = 0; i < n; i++) out[i] = a[i];
    for (int i = 0; i < m; i++) out[n + i] = b[i];
    for (int i = total / 2 - 1; i >= 0; i--) {
        p39SiftMax(out, total, i);
    }
    return total;
}
