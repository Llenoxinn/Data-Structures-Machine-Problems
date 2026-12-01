#include <cassert>
#include <iostream>

using namespace std;

struct AVLNode {
    int val;
    int height;
    AVLNode *left;
    AVLNode *right;
    AVLNode(int v) : val(v), height(0), left(NULL), right(NULL) {}
};

int h(AVLNode *n) { return n == NULL ? -1 : n->height; }

void fixH(AVLNode *n) {
    int lh = h(n->left), rh = h(n->right);
    n->height = 1 + (lh > rh ? lh : rh);
}

AVLNode *rotR(AVLNode *y) {
    AVLNode *x = y->left;
    y->left = x->right;
    x->right = y;
    fixH(y);
    fixH(x);
    return x;
}

AVLNode *rotL(AVLNode *x) {
    AVLNode *y = x->right;
    x->right = y->left;
    y->left = x;
    fixH(x);
    fixH(y);
    return y;
}

AVLNode *insertAVL(AVLNode *n, int x) {
    if (n == NULL) return new AVLNode(x);
    if (x < n->val) n->left = insertAVL(n->left, x);
    else if (x > n->val) n->right = insertAVL(n->right, x);
    else return n;

    fixH(n);
    int bf = h(n->right) - h(n->left);
    if (bf < -1 && x < n->left->val) return rotR(n);
    if (bf > 1 && x > n->right->val) return rotL(n);
    if (bf < -1 && x > n->left->val) { n->left = rotL(n->left); return rotR(n); }
    if (bf > 1 && x < n->right->val) { n->right = rotR(n->right); return rotL(n); }
    return n;
}

int countRange(AVLNode *n, int lo, int hi) {
    if (n == NULL) return 0;
    if (n->val < lo) return countRange(n->right, lo, hi);
    if (n->val > hi) return countRange(n->left, lo, hi);
    return 1 + countRange(n->left, lo, hi) + countRange(n->right, lo, hi);
}

void destroyAVL(AVLNode *n) {
    if (n == NULL) return;
    destroyAVL(n->left);
    destroyAVL(n->right);
    delete n;
}

int main() {
    AVLNode *root = NULL;
    for (int i = 1; i <= 31; i++) root = insertAVL(root, i);
    assert(h(root) == 4); // perfectly balanced 31-node tree!
    assert(countRange(root, 10, 20) == 11);
    assert(countRange(root, -5, 0) == 0);
    assert(countRange(root, 25, 100) == 7);
    destroyAVL(root);
    cout << "04-avl-range-count passed\n";
    return 0;
}
