// libs: lib/bintree.h
int countLeaves(BTNode *r) {
    if (r == NULL) return 0;
    if (r->left == NULL && r->right == NULL) return 1;
    return countLeaves(r->left) + countLeaves(r->right);
}

int countOneChild(BTNode *r) {
    if (r == NULL) return 0;
    int self = ((r->left == NULL) != (r->right == NULL)) ? 1 : 0;
    return self + countOneChild(r->left) + countOneChild(r->right);
}

int main() {
    // Numeric encoding of A..Q lecture shape: A=1 D=2 E=3 H=4 I=5 J=6 L=7 P=8 Q=9
    BTNode *r = new BTNode(1);
    r->left = new BTNode(2);
    r->right = new BTNode(3);
    r->left->left = new BTNode(4);
    r->left->right = new BTNode(5);
    r->left->right->left = new BTNode(8);
    r->right->left = new BTNode(6);
    r->right->right = new BTNode(7);
    r->right->left->right = new BTNode(9);

    printf("pre:  "); btPreOrder(r);  printf("\n");
    printf("in:   "); btInOrder(r);   printf("\n");
    printf("post: "); btPostOrder(r); printf("\n");
    int total = btCount(r);
    int leaves = countLeaves(r);
    printf("total=%d leaves=%d internal=%d oneChild=%d\n",
           total, leaves, total - leaves, countOneChild(r));
    btDestroy(r);
    return 0;
}
