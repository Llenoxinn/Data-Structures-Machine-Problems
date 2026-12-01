// Level sums and zigzag level order using queue and stack (no vector).
int levelSums(BTNode *r, long long out[]) {
    if (r == NULL) return 0;
    queue<BTNode *> q;
    q.push(r);
    int levels = 0;
    while (!q.empty()) {
        int cnt = (int)q.size();
        long long sum = 0;
        for (int i = 0; i < cnt; i++) {
            BTNode *cur = q.front();
            q.pop();
            sum += cur->item;
            if (cur->left != NULL) q.push(cur->left);
            if (cur->right != NULL) q.push(cur->right);
        }
        out[levels++] = sum;
    }
    return levels;
}

int zigzagLevelOrder(BTNode *r, int out[]) {
    if (r == NULL) return 0;
    queue<BTNode *> q;
    q.push(r);
    int written = 0;
    bool leftToRight = true;
    while (!q.empty()) {
        int cnt = (int)q.size();
        stack<int> rev;
        for (int i = 0; i < cnt; i++) {
            BTNode *cur = q.front();
            q.pop();
            if (leftToRight) out[written++] = cur->item;
            else rev.push(cur->item);
            if (cur->left != NULL) q.push(cur->left);
            if (cur->right != NULL) q.push(cur->right);
        }
        while (!rev.empty()) {
            out[written++] = rev.top();
            rev.pop();
        }
        leftToRight = !leftToRight;
    }
    return written;
}
