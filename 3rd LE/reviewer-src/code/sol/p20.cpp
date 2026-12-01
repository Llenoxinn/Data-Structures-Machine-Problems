// Full Splay Tree implementing split, join, insert-by-split, and remove-by-join.
class SplayFull {
private:
    SplayNode *root;
    int size;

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

    void splay(SplayNode *x) {
        while (x != NULL && x->parent != NULL) {
            SplayNode *p = x->parent;
            SplayNode *g = p->parent;
            if (g == NULL) {
                if (x == p->left) rotR(p);
                else rotL(p);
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

    int countSub(SplayNode *n) {
        if (n == NULL) return 0;
        return 1 + countSub(n->left) + countSub(n->right);
    }

    void destroySub(SplayNode *r) {
        SplayNode *cur = r;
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
    }

public:
    SplayFull() : root(NULL), size(0) {}
    ~SplayFull() { destroySub(root); root = NULL; size = 0; }

    bool access(int x) {
        if (root == NULL) return false;
        SplayNode *cur = root, *last = NULL;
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

    void split(int pivot, SplayFull &leftT, SplayFull &rightT) {
        destroySub(leftT.root);
        destroySub(rightT.root);
        leftT.root = rightT.root = NULL;
        leftT.size = rightT.size = 0;
        if (root == NULL) return;

        access(pivot);
        if (root->item <= pivot) {
            leftT.root = root;
            rightT.root = root->right;
            root->right = NULL;
            if (rightT.root != NULL) rightT.root->parent = NULL;
        } else {
            leftT.root = root->left;
            rightT.root = root;
            root->left = NULL;
            if (leftT.root != NULL) leftT.root->parent = NULL;
        }
        leftT.size = countSub(leftT.root);
        rightT.size = size - leftT.size;
        root = NULL;
        size = 0;
    }

    void join(SplayFull &rightT) {
        if (rightT.root == NULL) return;
        if (root == NULL) {
            root = rightT.root;
            size = rightT.size;
            rightT.root = NULL;
            rightT.size = 0;
            return;
        }
        SplayNode *mx = root;
        while (mx->right != NULL) mx = mx->right;
        splay(mx);
        root->right = rightT.root;
        rightT.root->parent = root;
        size += rightT.size;
        rightT.root = NULL;
        rightT.size = 0;
    }

    bool insert(int x) {
        if (root == NULL) {
            root = new SplayNode(x);
            size = 1;
            return true;
        }
        if (access(x)) return false;
        SplayNode *n = new SplayNode(x);
        if (x < root->item) {
            n->left = root->left;
            if (n->left != NULL) n->left->parent = n;
            n->right = root;
            root->left = NULL;
            root->parent = n;
        } else {
            n->right = root->right;
            if (n->right != NULL) n->right->parent = n;
            n->left = root;
            root->right = NULL;
            root->parent = n;
        }
        root = n;
        size++;
        return true;
    }

    bool remove(int x) {
        if (!access(x)) return false;
        SplayNode *L = root->left;
        SplayNode *R = root->right;
        delete root;
        size--;
        if (L != NULL) L->parent = NULL;
        if (R != NULL) R->parent = NULL;
        if (L == NULL) {
            root = R;
        } else {
            root = L;
            SplayNode *mx = root;
            while (mx->right != NULL) mx = mx->right;
            splay(mx);
            root->right = R;
            if (R != NULL) R->parent = root;
        }
        return true;
    }

    int getSize() { return size; }
    SplayNode *rootPtr() { return root; }
};
