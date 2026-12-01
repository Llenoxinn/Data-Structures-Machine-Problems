// libs: lib/bst.h
void insertBad(BSTNode *r, int x) {
    if (r == NULL) {
        r = new BSTNode(x);
        return;
    }
    if (x < r->item) insertBad(r->left, x);
    else insertBad(r->right, x);
}

void dumpPre(BSTNode *r) {
    if (r == NULL) return;
    printf("%d(p=%d) ", r->item, r->parent ? r->parent->item : -1);
    dumpPre(r->left);
    dumpPre(r->right);
}

int main() {
    BSTNode *a = NULL;
    insertBad(a, 10);
    insertBad(a, 5);
    printf("empty + insertBad: a is %s\n", a == NULL ? "NULL" : "set");

    BSTNode *b = NULL;
    int seq[] = {10, 5, 10, 10, 12};
    for (int i = 0; i < 5; i++) bstRInsertDup(&b, seq[i]);
    insertBad(b, 7); // b is non-NULL, wait: b->right/left passed by value!
    printf("after dup-right & insertBad(b,7): ");
    dumpPre(b);
    printf("\n");
    bstDestroyNodes(b);
    return 0;
}
