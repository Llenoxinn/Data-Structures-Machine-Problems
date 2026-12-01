#include <cassert>
#include <iostream>

using namespace std;

struct Node {
    int val;
    Node *left, *right, *parent;
    Node(int v) : val(v), left(NULL), right(NULL), parent(NULL) {}
};

class SplaySim {
private:
    Node *root;

    void rotL(Node *x) {
        Node *y = x->right;
        Node *p = x->parent;
        x->right = y->left;
        if (y->left) y->left->parent = x;
        y->left = x; x->parent = y; y->parent = p;
        if (!p) root = y;
        else if (p->left == x) p->left = y;
        else p->right = y;
    }

    void rotR(Node *x) {
        Node *y = x->left;
        Node *p = x->parent;
        x->left = y->right;
        if (y->right) y->right->parent = x;
        y->right = x; x->parent = y; y->parent = p;
        if (!p) root = y;
        else if (p->left == x) p->left = y;
        else p->right = y;
    }

    void splay(Node *x) {
        while (x && x->parent) {
            Node *p = x->parent, *g = p->parent;
            if (!g) {
                if (x == p->left) rotR(p); else rotL(p);
            } else if (x == p->left && p == g->left) {
                rotR(g); rotR(p);
            } else if (x == p->right && p == g->right) {
                rotL(g); rotL(p);
            } else if (x == p->right && p == g->left) {
                rotL(p); rotR(g);
            } else {
                rotR(p); rotL(g);
            }
        }
    }

    void destroy(Node *n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    SplaySim() : root(NULL) {}
    ~SplaySim() { destroy(root); }

    void insert(int x) {
        if (!root) { root = new Node(x); return; }
        Node *cur = root, *prev = NULL;
        while (cur) {
            if (cur->val == x) { splay(cur); return; }
            prev = cur;
            cur = (x < cur->val) ? cur->left : cur->right;
        }
        Node *n = new Node(x);
        n->parent = prev;
        if (x < prev->val) prev->left = n; else prev->right = n;
        splay(n);
    }

    int accessDepth(int x) {
        int steps = 1;
        Node *cur = root, *last = NULL;
        while (cur) {
            last = cur;
            if (cur->val == x) { splay(cur); return steps; }
            cur = (x < cur->val) ? cur->left : cur->right;
            steps++;
        }
        if (last) splay(last);
        return -1;
    }

    int rootVal() { return root ? root->val : -1; }
};

int main() {
    SplaySim sp;
    for (int i = 1; i <= 50; i++) sp.insert(i);
    assert(sp.rootVal() == 50);

    // First lookup of cold key 1 pays full depth, repeat lookup costs 1 step!
    int firstSteps = sp.accessDepth(1);
    assert(firstSteps > 10);
    assert(sp.rootVal() == 1);
    assert(sp.accessDepth(1) == 1);
    cout << "05-splay-locality passed\n";
    return 0;
}
