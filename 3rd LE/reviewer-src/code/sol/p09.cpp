bool validBSTBounded(BSTNode *r, long long lo, long long hi) {
    if (r == NULL) return true;
    if (r->item <= lo || r->item >= hi) return false;
    return validBSTBounded(r->left, lo, r->item) &&
           validBSTBounded(r->right, r->item, hi);
}

bool isValidBST(BSTNode *r) {
    return validBSTBounded(r, (long long)INT_MIN - 1, (long long)INT_MAX + 1);
}
