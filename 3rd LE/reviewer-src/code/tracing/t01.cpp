// libs: lib/bintree.h
int main() {
    BTNode *root = NULL;
    printf("empty: h=%d n=%d\n", btHeight(root), btCount(root));

    btInsertLevel(&root, 10);
    printf("1 node: h=%d n=%d\n", btHeight(root), btCount(root));

    for (int v = 20; v <= 70; v += 10) {
        btInsertLevel(&root, v);
    }
    printf("7 nodes: h=%d n=%d\n", btHeight(root), btCount(root));
    printf("level: "); btLevelOrder(root); printf("\n");
    printf("in:    "); btInOrder(root);    printf("\n");
    printf("parent(50)=%d parent(70)=%d\n",
           root->left->right->parent->item,
           root->right->right->parent->item);
    btDestroy(root);
    return 0;
}
