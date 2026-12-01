// libs: lib/avl.h
void printPreAVL(AVLNode *r) {
    if (r == NULL) return;
    printf("%d ", r->item);
    printPreAVL(r->left);
    printPreAVL(r->right);
}

int main() {
    AVLTree t;
    int keys[] = {10, 20, 30, 40, 50, 60, 70, 80, 71, 61, 51, 41, 31, 21, 11};
    for (int i = 0; i < 15; i++) {
        t.insert(keys[i]);
        printf("insert %2d -> root=%2d height=%d valid=%d\n",
               keys[i], t.rootPtr()->item, t.height(), t.isValidAVL() ? 1 : 0);
    }

    int probes = 0;
    int f = t.searchProbes(31, probes);
    printf("search(31): found=%d probes=%d\n", f, probes);

    t.remove(80);
    printf("remove 80 -> root=%2d height=%d valid=%d\n",
           t.rootPtr()->item, t.height(), t.isValidAVL() ? 1 : 0);
    printf("Preorder after delete 80: ");
    printPreAVL(t.rootPtr());
    printf("\n");
    return 0;
}
