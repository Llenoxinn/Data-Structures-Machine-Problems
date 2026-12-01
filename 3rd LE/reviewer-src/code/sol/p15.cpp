int balancedHeightOrFail(BTNode *r) {
    if (r == NULL) return -1;
    int lh = balancedHeightOrFail(r->left);
    if (lh == -2) return -2;
    int rh = balancedHeightOrFail(r->right);
    if (rh == -2) return -2;
    int diff = lh - rh;
    if (diff < -1 || diff > 1) return -2;
    return 1 + (lh > rh ? lh : rh);
}

bool isHeightBalanced(BTNode *r) {
    return balancedHeightOrFail(r) != -2;
}

// Minimum number of nodes N(h) in an AVL tree of height h >= 0.
long long minAVLNodes(int h) {
    if (h < 0) return 0;
    if (h == 0) return 1;
    if (h == 1) return 2;
    long long prev2 = 1;
    long long prev1 = 2;
    for (int i = 2; i <= h; i++) {
        long long cur = 1 + prev1 + prev2;
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}
