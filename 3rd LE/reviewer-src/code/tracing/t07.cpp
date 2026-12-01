// libs: lib/bst.h
void showIn(BSTNode *r) {
    if (r == NULL) return;
    showIn(r->left);
    printf("%d ", r->item);
    showIn(r->right);
}

int main() {
    BST t;
    int a[] = {50, 25, 80, 10, 36, 60, 91, 55, 84};
    for (int i = 0; i < 9; i++) t.insert(a[i]);

    t.remove(84); // Case 1: leaf
    t.remove(80); // Case 3: two children (80 -> succ 91? Wait: 60..91 -> succ 91)
    printf("after 84,80: root=%d R=%d R->parent=%d\n",
           t.rootPtr()->item, t.rootPtr()->right->item,
           t.rootPtr()->right->parent->item);

    t.remove(50); // Case 3: root replaced by inorder successor 55
    printf("after 50: root=%d R=%d R->L=%s parent(R)=%d\n",
           t.rootPtr()->item,
           t.rootPtr()->right->item,
           t.rootPtr()->right->left == NULL ? "NULL" : "node",
           t.rootPtr()->right->parent->item);
    printf("in: "); showIn(t.rootPtr()); printf("\n");
    return 0;
}
