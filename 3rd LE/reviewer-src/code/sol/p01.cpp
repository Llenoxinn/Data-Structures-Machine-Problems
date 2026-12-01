// Recursive and iterative BFS structural metrics on BTNode (lib/bintree.h).
int treeHeightRec(BTNode *r) {
    if (r == NULL) return -1;
    int lh = treeHeightRec(r->left);
    int rh = treeHeightRec(r->right);
    return 1 + (lh > rh ? lh : rh);
}

int treeCountRec(BTNode *r) {
    if (r == NULL) return 0;
    return 1 + treeCountRec(r->left) + treeCountRec(r->right);
}

int treeLeafCountRec(BTNode *r) {
    if (r == NULL) return 0;
    if (r->left == NULL && r->right == NULL) return 1;
    return treeLeafCountRec(r->left) + treeLeafCountRec(r->right);
}

int treeInternalCountRec(BTNode *r) {
    if (r == NULL || (r->left == NULL && r->right == NULL)) return 0;
    return 1 + treeInternalCountRec(r->left) + treeInternalCountRec(r->right);
}

int treeHeightBFS(BTNode *r) {
    if (r == NULL) return -1;
    queue<BTNode *> q;
    q.push(r);
    int height = -1;
    while (!q.empty()) {
        int levelSize = (int)q.size();
        height++;
        for (int i = 0; i < levelSize; i++) {
            BTNode *cur = q.front();
            q.pop();
            if (cur->left != NULL) q.push(cur->left);
            if (cur->right != NULL) q.push(cur->right);
        }
    }
    return height;
}

int treeCountBFS(BTNode *r) {
    if (r == NULL) return 0;
    queue<BTNode *> q;
    q.push(r);
    int total = 0;
    while (!q.empty()) {
        BTNode *cur = q.front();
        q.pop();
        total++;
        if (cur->left != NULL) q.push(cur->left);
        if (cur->right != NULL) q.push(cur->right);
    }
    return total;
}

int treeLeafCountBFS(BTNode *r) {
    if (r == NULL) return 0;
    queue<BTNode *> q;
    q.push(r);
    int leaves = 0;
    while (!q.empty()) {
        BTNode *cur = q.front();
        q.pop();
        if (cur->left == NULL && cur->right == NULL) leaves++;
        if (cur->left != NULL) q.push(cur->left);
        if (cur->right != NULL) q.push(cur->right);
    }
    return leaves;
}
