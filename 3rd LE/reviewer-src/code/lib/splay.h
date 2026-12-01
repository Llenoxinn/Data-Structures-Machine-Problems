#ifndef THIRD_LE_SPLAY_H
#define THIRD_LE_SPLAY_H

struct SplayNode {
    int item;
    SplayNode *left;
    SplayNode *right;
    SplayNode *parent;

    SplayNode(int x) {
        item = x;
        left = NULL;
        right = NULL;
        parent = NULL;
    }
};

class SplayTree {
private:
    SplayNode *root;
    int sz;

    void rotateLeft(SplayNode *x) {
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

    void rotateRight(SplayNode *x) {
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

    int countSubtree(SplayNode *n) const {
        if (n == NULL) return 0;
        return 1 + countSubtree(n->left) + countSubtree(n->right);
    }

    SplayNode *cloneSubtree(SplayNode *n, SplayNode *p) const {
        if (n == NULL) return NULL;
        SplayNode *copy = new SplayNode(n->item);
        copy->parent = p;
        copy->left = cloneSubtree(n->left, copy);
        copy->right = cloneSubtree(n->right, copy);
        return copy;
    }

    bool checkValid(SplayNode *n, SplayNode *expectedParent, long long lo, long long hi) const {
        if (n == NULL) return true;
        if (n->parent != expectedParent) return false;
        if (n->item <= lo || n->item >= hi) return false;
        return checkValid(n->left, n, lo, n->item) &&
               checkValid(n->right, n, n->item, hi);
    }

public:
    SplayTree() {
        root = NULL;
        sz = 0;
    }

    SplayTree(const SplayTree &other) {
        root = cloneSubtree(other.root, NULL);
        sz = other.sz;
    }

    SplayTree &operator=(const SplayTree &other) {
        if (this == &other) return *this;
        clear();
        root = cloneSubtree(other.root, NULL);
        sz = other.sz;
        return *this;
    }

    ~SplayTree() {
        clear();
    }

    void clear() {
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
        sz = 0;
    }

    void splay(SplayNode *x) {
        if (x == NULL) return;
        while (x->parent != NULL) {
            SplayNode *p = x->parent;
            SplayNode *g = p->parent;
            if (g == NULL) {
                if (x == p->left) rotateRight(p);
                else rotateLeft(p);
            } else if (x == p->left && p == g->left) {
                rotateRight(g);
                rotateRight(p);
            } else if (x == p->right && p == g->right) {
                rotateLeft(g);
                rotateLeft(p);
            } else if (x == p->right && p == g->left) {
                rotateLeft(p);
                rotateRight(g);
            } else {
                rotateRight(p);
                rotateLeft(g);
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

    bool search(int x) {
        return access(x);
    }

    bool insert(int x) {
        if (root == NULL) {
            root = new SplayNode(x);
            sz = 1;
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
        sz++;
        return true;
    }

    bool remove(int x) {
        if (!access(x)) return false;
        SplayNode *L = root->left;
        SplayNode *R = root->right;
        delete root;
        sz--;

        if (L != NULL) L->parent = NULL;
        if (R != NULL) R->parent = NULL;

        if (L == NULL) {
            root = R;
        } else {
            root = L;
            SplayNode *m = root;
            while (m->right != NULL) m = m->right;
            splay(m);
            root->right = R;
            if (R != NULL) R->parent = root;
        }
        return true;
    }

    // Splits keys <= x into leftOut and keys > x into rightOut (drains *this).
    void split(int x, SplayTree &leftOut, SplayTree &rightOut) {
        leftOut.clear();
        rightOut.clear();
        if (root == NULL) return;
        access(x);
        if (root->item <= x) {
            leftOut.root = root;
            rightOut.root = root->right;
            root->right = NULL;
            if (rightOut.root != NULL) rightOut.root->parent = NULL;
        } else {
            leftOut.root = root->left;
            rightOut.root = root;
            root->left = NULL;
            if (leftOut.root != NULL) leftOut.root->parent = NULL;
        }
        leftOut.sz = countSubtree(leftOut.root);
        rightOut.sz = sz - leftOut.sz;
        root = NULL;
        sz = 0;
    }

    // Assumes all keys in *this are strictly smaller than all keys in rightTree.
    void joinWith(SplayTree &rightTree) {
        if (rightTree.root == NULL) return;
        if (root == NULL) {
            root = rightTree.root;
            sz = rightTree.sz;
            rightTree.root = NULL;
            rightTree.sz = 0;
            return;
        }
        SplayNode *m = root;
        while (m->right != NULL) m = m->right;
        splay(m);
        root->right = rightTree.root;
        rightTree.root->parent = root;
        sz += rightTree.sz;
        rightTree.root = NULL;
        rightTree.sz = 0;
    }

    int getSize() const { return sz; }
    bool isEmpty() const { return sz == 0; }
    SplayNode *rootPtr() const { return root; }

    bool isValidBST() const {
        return checkValid(root, NULL, (long long)INT_MIN - 1, (long long)INT_MAX + 1);
    }
};

#endif
