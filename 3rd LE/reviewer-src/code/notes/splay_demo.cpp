// libs: lib/splay.h
void printPreSplay(SplayNode *r) {
    if (r == NULL) return;
    printf("%d ", r->item);
    printPreSplay(r->left);
    printPreSplay(r->right);
}

int main() {
    SplayTree t1, t2;
    int a1[] = {20, 10, 30, 25};
    int a2[] = {40, 35, 45};
    for (int i = 0; i < 4; i++) t1.insert(a1[i]);
    for (int i = 0; i < 3; i++) t2.insert(a2[i]);

    t1.joinWith(t2);
    printf("After join(t1, t2): root=%d size=%d pre: ",
           t1.rootPtr()->item, t1.getSize());
    printPreSplay(t1.rootPtr());
    printf("\n");

    t1.insert(33);
    printf("After insert(33): root=%d pre: ", t1.rootPtr()->item);
    printPreSplay(t1.rootPtr());
    printf("\n");

    t1.remove(35);
    printf("After remove(35): root=%d size=%d pre: ",
           t1.rootPtr()->item, t1.getSize());
    printPreSplay(t1.rootPtr());
    printf("\n");

    SplayTree leftPart, rightPart;
    t1.split(25, leftPart, rightPart);
    printf("After split(25): L(size=%d,root=%d) R(size=%d,root=%d)\n",
           leftPart.getSize(), leftPart.rootPtr()->item,
           rightPart.getSize(), rightPart.rootPtr()->item);
    return 0;
}
