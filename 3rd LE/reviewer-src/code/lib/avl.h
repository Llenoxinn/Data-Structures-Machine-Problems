#ifndef THIRD_LE_AVL_H
#define THIRD_LE_AVL_H

struct AVLNode {
    int item;
    int height;
    AVLNode *left;
    AVLNode *right;
    AVLNode *parent;

    AVLNode(int x) {
        item = x;
        height = 0;
        left = NULL;
        right = NULL;
        parent = NULL;
    }
};

class AVLTree {
private:
    AVLNode *root;
    int sz;

    int maxInt(int a, int b) const { return a > b ? a : b; }

    void updateHeight(AVLNode *n) {
        if (n != NULL) {
            n->height = 1 + maxInt(nodeHeight(n->left), nodeHeight(n->right));
        }
    }

    AVLNode *leftRotate(AVLNode *n) {
        AVLNode *p = n->parent;
        AVLNode *r = n->right;
        AVLNode *b = r->left;

        r->left = n;
        n->parent = r;
        n->right = b;
        if (b != NULL) b->parent = n;

        r->parent = p;
        if (p == NULL) {
            root = r;
        } else if (p->left == n) {
            p->left = r;
        } else {
            p->right = r;
        }

        updateHeight(n);
        updateHeight(r);
        return r;
    }

    AVLNode *rightRotate(AVLNode *n) {
        AVLNode *p = n->parent;
        AVLNode *l = n->left;
        AVLNode *b = l->right;

        l->right = n;
        n->parent = l;
        n->left = b;
        if (b != NULL) b->parent = n;

        l->parent = p;
        if (p == NULL) {
            root = l;
        } else if (p->left == n) {
            p->left = l;
        } else {
            p->right = l;
        }

        updateHeight(n);
        updateHeight(l);
        return l;
    }

    AVLNode *rebalance(AVLNode *n) {
        updateHeight(n);
        int bf = balanceFactor(n);
        if (bf > 1) {
            if (balanceFactor(n->right) < 0) {
                rightRotate(n->right);
            }
            return leftRotate(n);
        }
        if (bf < -1) {
            if (balanceFactor(n->left) > 0) {
                leftRotate(n->left);
            }
            return rightRotate(n);
        }
        return n;
    }

    bool checkValid(AVLNode *n, AVLNode *expectedParent, long long lo, long long hi) const {
        if (n == NULL) return true;
        if (n->parent != expectedParent) return false;
        if (n->item <= lo || n->item >= hi) return false;
        int lh = nodeHeight(n->left);
        int rh = nodeHeight(n->right);
        int expectedH = 1 + maxInt(lh, rh);
        if (n->height != expectedH) return false;
        int diff = rh - lh;
        if (diff < -1 || diff > 1) return false;
        return checkValid(n->left, n, lo, n->item) &&
               checkValid(n->right, n, n->item, hi);
    }

    AVLNode *cloneSubtree(AVLNode *n, AVLNode *p) const {
        if (n == NULL) return NULL;
        AVLNode *copy = new AVLNode(n->item);
        copy->height = n->height;
        copy->parent = p;
        copy->left = cloneSubtree(n->left, copy);
        copy->right = cloneSubtree(n->right, copy);
        return copy;
    }

public:
    AVLTree() {
        root = NULL;
        sz = 0;
    }

    AVLTree(const AVLTree &other) {
        root = cloneSubtree(other.root, NULL);
        sz = other.sz;
    }

    AVLTree &operator=(const AVLTree &other) {
        if (this == &other) return *this;
        clear();
        root = cloneSubtree(other.root, NULL);
        sz = other.sz;
        return *this;
    }

    ~AVLTree() {
        clear();
    }

    void clear() {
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
        sz = 0;
    }

    int nodeHeight(AVLNode *n) const {
        return (n == NULL) ? -1 : n->height;
    }

    // Lecture convention: balanceFactor = height(right) - height(left)
    int balanceFactor(AVLNode *n) const {
        if (n == NULL) return 0;
        return nodeHeight(n->right) - nodeHeight(n->left);
    }

    bool insert(int x) {
        if (root == NULL) {
            root = new AVLNode(x);
            sz = 1;
            return true;
        }
        AVLNode *cur = root;
        AVLNode *prev = NULL;
        while (cur != NULL) {
            if (x == cur->item) return false;
            prev = cur;
            if (x < cur->item) cur = cur->left;
            else cur = cur->right;
        }
        AVLNode *n = new AVLNode(x);
        n->parent = prev;
        if (x < prev->item) prev->left = n;
        else prev->right = n;
        sz++;

        cur = prev;
        while (cur != NULL) {
            cur = rebalance(cur);
            cur = cur->parent;
        }
        return true;
    }

    bool remove(int x) {
        AVLNode *z = root;
        while (z != NULL && z->item != x) {
            if (x < z->item) z = z->left;
            else z = z->right;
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
        if (child != NULL) child->parent = z->parent;

        if (z->parent == NULL) {
            root = child;
        } else if (z->parent->left == z) {
            z->parent->left = child;
        } else {
            z->parent->right = child;
        }
        delete z;
        sz--;

        AVLNode *cur = start;
        while (cur != NULL) {
            cur = rebalance(cur);
            cur = cur->parent;
        }
        return true;
    }

    bool search(int x) const {
        int dummy = 0;
        return searchProbes(x, dummy) == 1;
    }

    int searchProbes(int x, int &probes) const {
        probes = 0;
        AVLNode *cur = root;
        while (cur != NULL) {
            probes++;
            if (x == cur->item) return 1;
            if (x < cur->item) cur = cur->left;
            else cur = cur->right;
        }
        return 0;
    }

    int minimum() const {
        if (root == NULL) return INT_MIN;
        AVLNode *cur = root;
        while (cur->left != NULL) cur = cur->left;
        return cur->item;
    }

    int maximum() const {
        if (root == NULL) return INT_MIN;
        AVLNode *cur = root;
        while (cur->right != NULL) cur = cur->right;
        return cur->item;
    }

    int height() const { return nodeHeight(root); }
    int getSize() const { return sz; }
    bool isEmpty() const { return sz == 0; }
    AVLNode *rootPtr() const { return root; }

    bool isValidAVL() const {
        return checkValid(root, NULL, (long long)INT_MIN - 1, (long long)INT_MAX + 1);
    }
};

#endif
