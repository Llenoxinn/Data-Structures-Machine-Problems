// libs: lib/avl.h
void preH(AVLNode *n) {
    if (n == NULL) return;
    printf("%d(h=%d) ", n->item, n->height);
    preH(n->left);
    preH(n->right);
}

int main() {
    AVLTree rr;
    rr.insert(10); rr.insert(20);
    printf("RR before 30: root=%d h=%d\n", rr.rootPtr()->item, rr.height());
    rr.insert(30);
    printf("RR after  30: root=%d h=%d pre: ", rr.rootPtr()->item, rr.height());
    preH(rr.rootPtr()); printf("\n");

    AVLTree ll;
    ll.insert(30); ll.insert(20);
    printf("LL before 10: root=%d h=%d\n", ll.rootPtr()->item, ll.height());
    ll.insert(10);
    printf("LL after  10: root=%d h=%d pre: ", ll.rootPtr()->item, ll.height());
    preH(ll.rootPtr()); printf("\n");
    return 0;
}
