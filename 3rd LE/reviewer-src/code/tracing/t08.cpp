// libs: lib/bst.h
int main() {
    BST t;
    int a[] = {20, 10, 30, 5, 15, 25, 35};
    for (int i = 0; i < 7; i++) t.insert(a[i]);

    printf("anc(20,15)=%d anc(20,20)=%d desc(35,30)=%d\n",
           t.ancestor(20, 15) ? 1 : 0,
           t.ancestor(20, 20) ? 1 : 0,
           t.descendant(35, 30) ? 1 : 0);

    int keys[4] = {15, 35, 5, 20};
    for (int i = 0; i < 4; i++) {
        bool okS = false, okP = false;
        int s = t.successor(keys[i], okS);
        int p = t.predecessor(keys[i], okP);
        printf("k=%2d succ=%s(%d) pred=%s(%d)\n",
               keys[i], okS ? "ok" : "NONE", s, okP ? "ok" : "NONE", p);
    }
    return 0;
}
