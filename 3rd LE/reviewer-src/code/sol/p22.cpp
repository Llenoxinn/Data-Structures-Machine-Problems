// 0-indexed MP 13 array validator + pointer-based binary tree Min-Heap validator.
bool isMinHeapArr(int a[], int n) {
    for (int i = 0; i <= (n / 2) - 1; i++) {
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        if (l < n && a[i] > a[l]) return false;
        if (r < n && a[i] > a[r]) return false;
    }
    return true;
}

bool isBinaryTreeMinHeap(BTNode *root) {
    if (root == NULL) return true;
    queue<BTNode *> q;
    q.push(root);
    bool seenNull = false;

    while (!q.empty()) {
        BTNode *cur = q.front();
        q.pop();
        if (cur->left != NULL) {
            if (seenNull || cur->item > cur->left->item) return false;
            q.push(cur->left);
        } else {
            seenNull = true;
        }
        if (cur->right != NULL) {
            if (seenNull || cur->item > cur->right->item) return false;
            q.push(cur->right);
        } else {
            seenNull = true;
        }
    }
    return true;
}
