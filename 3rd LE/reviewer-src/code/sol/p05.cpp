BTNode *buildPreInRec(int pre[], int in[], int &preIdx,
                      int inLo, int inHi, BTNode *parent) {
    if (inLo > inHi) return NULL;
    int rootVal = pre[preIdx++];
    BTNode *root = new BTNode(rootVal);
    root->parent = parent;

    int split = inLo;
    while (split <= inHi && in[split] != rootVal) split++;

    root->left = buildPreInRec(pre, in, preIdx, inLo, split - 1, root);
    root->right = buildPreInRec(pre, in, preIdx, split + 1, inHi, root);
    return root;
}

BTNode *buildFromPreIn(int pre[], int in[], int n) {
    int preIdx = 0;
    return buildPreInRec(pre, in, preIdx, 0, n - 1, NULL);
}
