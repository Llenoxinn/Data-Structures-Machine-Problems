// libs: lib/avl.h
void showPre(AVLNode *n) {
    if (n == NULL) return;
    printf("%d ", n->item);
    showPre(n->left);
    showPre(n->right);
}

int main() {
    AVLTree t;
    int keys[] = {10, 20, 30, 40, 50, 60, 70, 80, 71, 61, 51, 41, 31, 21, 11};
    for (int i = 0; i < 15; i++) {
        int prevRoot = t.isEmpty() ? -1 : t.rootPtr()->item;
        t.insert(keys[i]);
        if (t.rootPtr()->item != prevRoot) {
            printf("step %2d (ins %2d): root %2d -> %2d\n",
                   i + 1, keys[i], prevRoot, t.rootPtr()->item);
        }
    }
    printf("before del(80): root=%d h=%d\n", t.rootPtr()->item, t.height());
    t.remove(80);
    printf("after  del(80): root=%d h=%d\n", t.rootPtr()->item, t.height());
    printf("pre: "); showPre(t.rootPtr()); printf("\n");
    return 0;
}
