// libs: lib/bintree.h
void mirrorWalk(BTNode *r) {
    if (r == NULL) {
        printf(". ");
        return;
    }
    printf("%d ", r->item);
    mirrorWalk(r->right);
    mirrorWalk(r->left);
    printf("%d ", r->item);
}

int depthWeightedSum(BTNode *r, int d) {
    if (r == NULL) return 0;
    return r->item * d + depthWeightedSum(r->left, d + 1) + depthWeightedSum(r->right, d + 1);
}

int countParentSmaller(BTNode *r) {
    if (r == NULL) return 0;
    int hit = 0;
    if (r->parent != NULL && r->parent->item < r->item) hit = 1;
    return hit + countParentSmaller(r->left) + countParentSmaller(r->right);
}

int main() {
    BTNode *r = NULL;
    int a[] = {5, 3, 8, 1, 7};
    for (int i = 0; i < 5; i++) btInsertLevel(&r, a[i]);
    printf("walk: "); mirrorWalk(r); printf("\n");
    printf("dsum=%d psmaller=%d\n",
           depthWeightedSum(r, 0), countParentSmaller(r));
    btDestroy(r);
    return 0;
}
