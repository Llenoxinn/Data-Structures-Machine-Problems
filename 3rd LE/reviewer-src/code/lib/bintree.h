#ifndef THIRD_LE_BINTREE_H
#define THIRD_LE_BINTREE_H

struct BTNode {
    int item;
    BTNode *left;
    BTNode *right;
    BTNode *parent;

    BTNode(int x) {
        item = x;
        left = NULL;
        right = NULL;
        parent = NULL;
    }
};

inline void btInsertLevel(BTNode **r, int x) {
    BTNode *n = new BTNode(x);
    if (*r == NULL) {
        *r = n;
        return;
    }
    queue<BTNode *> q;
    q.push(*r);
    while (!q.empty()) {
        BTNode *cur = q.front();
        q.pop();
        if (cur->left == NULL) {
            cur->left = n;
            n->parent = cur;
            return;
        }
        q.push(cur->left);
        if (cur->right == NULL) {
            cur->right = n;
            n->parent = cur;
            return;
        }
        q.push(cur->right);
    }
}

inline void btPreOrder(BTNode *r) {
    if (r == NULL) return;
    cout << r->item << " ";
    btPreOrder(r->left);
    btPreOrder(r->right);
}

inline void btInOrder(BTNode *r) {
    if (r == NULL) return;
    btInOrder(r->left);
    cout << r->item << " ";
    btInOrder(r->right);
}

inline void btPostOrder(BTNode *r) {
    if (r == NULL) return;
    btPostOrder(r->left);
    btPostOrder(r->right);
    cout << r->item << " ";
}

inline void btLevelOrder(BTNode *r) {
    if (r == NULL) return;
    queue<BTNode *> q;
    q.push(r);
    while (!q.empty()) {
        BTNode *cur = q.front();
        q.pop();
        cout << cur->item << " ";
        if (cur->left != NULL) q.push(cur->left);
        if (cur->right != NULL) q.push(cur->right);
    }
}

inline int btCount(BTNode *r) {
    if (r == NULL) return 0;
    return 1 + btCount(r->left) + btCount(r->right);
}

inline int btHeight(BTNode *r) {
    if (r == NULL) return -1;
    int lh = btHeight(r->left);
    int rh = btHeight(r->right);
    return 1 + (lh > rh ? lh : rh);
}

inline void btDestroy(BTNode *r) {
    if (r == NULL) return;
    btDestroy(r->left);
    btDestroy(r->right);
    delete r;
}

#endif
