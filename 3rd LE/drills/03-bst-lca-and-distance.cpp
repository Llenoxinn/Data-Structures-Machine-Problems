#include <cassert>
#include <iostream>

using namespace std;

struct Node {
    int val;
    Node *left;
    Node *right;
    Node(int v) : val(v), left(NULL), right(NULL) {}
};

void insertBST(Node *&r, int x) {
    if (r == NULL) { r = new Node(x); return; }
    if (x < r->val) insertBST(r->left, x);
    else if (x > r->val) insertBST(r->right, x);
}

Node *bstLCA(Node *r, int a, int b) {
    int lo = (a < b) ? a : b;
    int hi = (a > b) ? a : b;
    while (r != NULL) {
        if (hi < r->val) r = r->left;
        else if (lo > r->val) r = r->right;
        else return r;
    }
    return NULL;
}

int distFrom(Node *r, int target) {
    int d = 0;
    while (r != NULL) {
        if (target == r->val) return d;
        r = (target < r->val) ? r->left : r->right;
        d++;
    }
    return -1;
}

int bstDistance(Node *r, int a, int b) {
    Node *lca = bstLCA(r, a, b);
    if (lca == NULL) return -1;
    int d1 = distFrom(lca, a);
    int d2 = distFrom(lca, b);
    if (d1 < 0 || d2 < 0) return -1;
    return d1 + d2;
}

void destroyTree(Node *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    Node *r = NULL;
    int vals[] = {20, 10, 30, 5, 15, 25, 35, 12};
    for (int v : vals) insertBST(r, v);

    assert(bstLCA(r, 5, 12)->val == 10);
    assert(bstLCA(r, 12, 35)->val == 20);
    assert(bstDistance(r, 5, 12) == 3);
    assert(bstDistance(r, 12, 35) == 5);
    assert(bstDistance(r, 20, 20) == 0);
    assert(bstDistance(r, 5, 999) == -1);
    destroyTree(r);
    cout << "03-bst-lca-and-distance passed\n";
    return 0;
}
