// Full AVL Tree with insert, cascading bottom-up remove, and invariant verifier.
class FullAVL {
private:
    AVLNode *root;
    int size;

    int h(AVLNode *n) { return (n == NULL) ? -1 : n->height; }
    int bf(AVLNode *n) { return (n == NULL) ? 0 : h(n->right) - h(n->left); }

    void fixH(AVLNode *n) {
        int lh = h(n->left), rh = h(n->right);
        n->height = 1 + (lh > rh ? lh : rh);
    }

    AVLNode *rotL(AVLNode *n) {
        AVLNode *p = n->parent;
        AVLNode *r = n->right;
        AVLNode *b = r->left;
        r->left = n;
        n->parent = r;
        n->right = b;
        if (b != NULL) b->parent = n;
        r->parent = p;
        if (p == NULL) root = r;
        else if (p->left == n) p->left = r;
        else p->right = r;
        fixH(n);
        fixH(r);
        return r;
    }

    AVLNode *rotR(AVLNode *n) {
        AVLNode *p = n->parent;
        AVLNode *l = n->left;
        AVLNode *b = l->right;
        l->right = n;
        n->parent = l;
        n->left = b;
        if (b != NULL) b->parent = n;
        l->parent = p;
        if (p == NULL) root = l;
        else if (p->left == n) p->left = l;
        else p->right = l;
        fixH(n);
        fixH(l);
        return l;
    }

    AVLNode *rebalanceUp(AVLNode *n) {
        fixH(n);
        int b = bf(n);
        if (b > 1) {
            if (bf(n->right) < 0) rotR(n->right);
            return rotL(n);
        }
        if (b < -1) {
            if (bf(n->left) > 0) rotL(n->left);
            return rotR(n);
        }
        return n;
    }

    bool verifyNode(AVLNode *n, AVLNode *expectedP, long long lo, long long hi) {
        if (n == NULL) return true;
        if (n->parent != expectedP) return false;
        if (n->item <= lo || n->item >= hi) return false;
        int lh = h(n->left), rh = h(n->right);
        if (n->height != 1 + (lh > rh ? lh : rh)) return false;
        int d = rh - lh;
        if (d < -1 || d > 1) return false;
        return verifyNode(n->left, n, lo, n->item) &&
               verifyNode(n->right, n, n->item, hi);
    }

public:
    FullAVL() : root(NULL), size(0) {}

    ~FullAVL() {
        AVLNode *cur = root;
        while (cur != NULL) {
            if (cur->left != NULL) {
                AVLNode *nxt = cur->left;
                cur->left = NULL;
                cur = nxt;
            } else if (cur->right != NULL) {
                AVLNode *nxt = cur->right;
                cur->right = NULL;
                cur = nxt;
            } else {
                AVLNode *p = cur->parent;
                delete cur;
                cur = p;
            }
        }
        root = NULL;
        size = 0;
    }

    bool insert(int x) {
        if (root == NULL) {
            root = new AVLNode(x);
            size = 1;
            return true;
        }
        AVLNode *cur = root, *prev = NULL;
        while (cur != NULL) {
            if (x == cur->item) return false;
            prev = cur;
            cur = (x < cur->item) ? cur->left : cur->right;
        }
        AVLNode *n = new AVLNode(x);
        n->parent = prev;
        if (x < prev->item) prev->left = n;
        else prev->right = n;
        size++;

        cur = prev;
        while (cur != NULL) {
            cur = rebalanceUp(cur);
            cur = cur->parent;
        }
        return true;
    }

    bool remove(int x) {
        AVLNode *z = root;
        while (z != NULL && z->item != x) {
            z = (x < z->item) ? z->left : z->right;
        }
        if (z == NULL) return false;

        if (z->left != NULL && z->right != NULL) {
            AVLNode *succ = z->right;
            while (succ->left != NULL) succ = succ->left;
            z->item = succ->item;
            z = succ;
        }

        AVLNode *start = z->parent;
        AVLNode *child = (z->left != NULL) ? z->left : z->right;
        if (child != NULL) child->parent = start;
        if (start == NULL) root = child;
        else if (start->left == z) start->left = child;
        else start->right = child;
        delete z;
        size--;

        // Deletion can shrink subtree height -> walk all the way to root
        AVLNode *cur = start;
        while (cur != NULL) {
            cur = rebalanceUp(cur);
            cur = cur->parent;
        }
        return true;
    }

    bool contains(int x) {
        AVLNode *cur = root;
        while (cur != NULL) {
            if (x == cur->item) return true;
            cur = (x < cur->item) ? cur->left : cur->right;
        }
        return false;
    }

    bool isBalancedAVL() {
        return verifyNode(root, NULL, (long long)INT_MIN - 1, (long long)INT_MAX + 1);
    }

    int getSize() { return size; }
    AVLNode *rootPtr() { return root; }
};
