// Core Splay Tree operations: zig, zig-zig (grandparent first),
// zig-zag (parent first), and access(x) splaying last visited node if absent.
class SplayCore {
private:
    SplayNode *root;

    void rotL(SplayNode *x) {
        SplayNode *y = x->right;
        SplayNode *p = x->parent;
        x->right = y->left;
        if (y->left != NULL) y->left->parent = x;
        y->left = x;
        x->parent = y;
        y->parent = p;
        if (p == NULL) root = y;
        else if (p->left == x) p->left = y;
        else p->right = y;
    }

    void rotR(SplayNode *x) {
        SplayNode *y = x->left;
        SplayNode *p = x->parent;
        x->left = y->right;
        if (y->right != NULL) y->right->parent = x;
        y->right = x;
        x->parent = y;
        y->parent = p;
        if (p == NULL) root = y;
        else if (p->left == x) p->left = y;
        else p->right = y;
    }

public:
    SplayCore() : root(NULL) {}

    ~SplayCore() {
        SplayNode *cur = root;
        while (cur != NULL) {
            if (cur->left != NULL) {
                SplayNode *nxt = cur->left;
                cur->left = NULL;
                cur = nxt;
            } else if (cur->right != NULL) {
                SplayNode *nxt = cur->right;
                cur->right = NULL;
                cur = nxt;
            } else {
                SplayNode *p = cur->parent;
                delete cur;
                cur = p;
            }
        }
        root = NULL;
    }

    void splay(SplayNode *x) {
        if (x == NULL) return;
        while (x->parent != NULL) {
            SplayNode *p = x->parent;
            SplayNode *g = p->parent;
            if (g == NULL) {
                if (x == p->left) rotR(p);
                else rotL(p);
            } else if (x == p->left && p == g->left) {
                rotR(g);
                rotR(p);
            } else if (x == p->right && p == g->right) {
                rotL(g);
                rotL(p);
            } else if (x == p->right && p == g->left) {
                rotL(p);
                rotR(g);
            } else {
                rotR(p);
                rotL(g);
            }
        }
    }

    bool access(int x) {
        if (root == NULL) return false;
        SplayNode *cur = root;
        SplayNode *last = NULL;
        while (cur != NULL) {
            last = cur;
            if (x == cur->item) {
                splay(cur);
                return true;
            }
            cur = (x < cur->item) ? cur->left : cur->right;
        }
        splay(last);
        return false;
    }

    bool insertRawAndSplay(int x) {
        if (root == NULL) {
            root = new SplayNode(x);
            return true;
        }
        SplayNode *cur = root, *prev = NULL;
        while (cur != NULL) {
            if (x == cur->item) {
                splay(cur);
                return false;
            }
            prev = cur;
            cur = (x < cur->item) ? cur->left : cur->right;
        }
        SplayNode *n = new SplayNode(x);
        n->parent = prev;
        if (x < prev->item) prev->left = n;
        else prev->right = n;
        splay(n);
        return true;
    }

    SplayNode *rootPtr() { return root; }
};
