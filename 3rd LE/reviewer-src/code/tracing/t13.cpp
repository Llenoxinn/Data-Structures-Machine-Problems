// libs: lib/avl.h
void dumpPreAVL13(AVLNode *n) {
    if (n == NULL) return;
    printf("%d(h=%d) ", n->item, n->height);
    dumpPreAVL13(n->left);
    dumpPreAVL13(n->right);
}

int main() {
    AVLTree t;
    // 12-node Fibonacci AVL tree (height 4) built with 0 rotations on insert
    int keys[] = {50, 30, 80, 20, 40, 65, 90, 10, 60, 85, 100, 95};
    for (int i = 0; i < 12; i++) t.insert(keys[i]);

    printf("before remove(40): size=%d root=%d h=%d valid=%d\n",
           t.getSize(), t.rootPtr()->item, t.height(), t.isValidAVL() ? 1 : 0);
    t.remove(40);
    printf("after  remove(40): size=%d root=%d h=%d valid=%d\n",
           t.getSize(), t.rootPtr()->item, t.height(), t.isValidAVL() ? 1 : 0);
    printf("pre: "); dumpPreAVL13(t.rootPtr()); printf("\n");
    return 0;
}
