// libs: lib/avl.h
void preBF(AVLNode *n) {
    if (n == NULL) return;
    int lh = n->left ? n->left->height : -1;
    int rh = n->right ? n->right->height : -1;
    printf("%d(bf=%d) ", n->item, rh - lh);
    preBF(n->left);
    preBF(n->right);
}

int main() {
    AVLTree rl;
    rl.insert(10); rl.insert(20); rl.insert(15);
    printf("RL root=%d pre: ", rl.rootPtr()->item);
    preBF(rl.rootPtr()); printf("\n");

    AVLTree lr;
    lr.insert(10); lr.insert(5); lr.insert(8);
    printf("LR root=%d pre: ", lr.rootPtr()->item);
    preBF(lr.rootPtr()); printf("\n");

    // 5-node RL inside larger tree: 10, 5, 20, 25, 15 -> trigger at 20 or insert 12
    AVLTree sub;
    int seq[] = {20, 10, 40, 30, 50, 25};
    for (int i = 0; i < 6; i++) {
        sub.insert(seq[i]);
        printf("ins %2d -> root=%d h=%d\n", seq[i], sub.rootPtr()->item, sub.height());
    }
    return 0;
}
