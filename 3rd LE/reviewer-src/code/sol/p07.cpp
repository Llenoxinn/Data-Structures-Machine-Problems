BTNode *lcaRec(BTNode *r, int a, int b) {
    if (r == NULL || r->item == a || r->item == b) return r;
    BTNode *L = lcaRec(r->left, a, b);
    BTNode *R = lcaRec(r->right, a, b);
    if (L != NULL && R != NULL) return r;
    return (L != NULL) ? L : R;
}

bool containsKeyBT(BTNode *r, int k) {
    if (r == NULL) return false;
    if (r->item == k) return true;
    return containsKeyBT(r->left, k) || containsKeyBT(r->right, k);
}

BTNode *lcaBinaryTree(BTNode *r, int a, int b) {
    if (!containsKeyBT(r, a) || !containsKeyBT(r, b)) return NULL;
    return lcaRec(r, a, b);
}

int maxPathGain(BTNode *r, int &bestSum) {
    if (r == NULL) return 0;
    int leftGain = maxPathGain(r->left, bestSum);
    int rightGain = maxPathGain(r->right, bestSum);
    if (leftGain < 0) leftGain = 0;
    if (rightGain < 0) rightGain = 0;

    int throughNode = r->item + leftGain + rightGain;
    if (throughNode > bestSum) bestSum = throughNode;
    return r->item + (leftGain > rightGain ? leftGain : rightGain);
}

int maxPathSum(BTNode *r) {
    if (r == NULL) return 0;
    int bestSum = INT_MIN;
    maxPathGain(r, bestSum);
    return bestSum;
}
