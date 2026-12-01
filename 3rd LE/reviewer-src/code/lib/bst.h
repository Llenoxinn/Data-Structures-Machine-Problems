#ifndef THIRD_LE_BST_H
#define THIRD_LE_BST_H

struct BSTNode {
    int item;
    BSTNode *left;
    BSTNode *right;
    BSTNode *parent;

    BSTNode(int x) {
        item = x;
        left = NULL;
        right = NULL;
        parent = NULL;
    }
};

inline void bstRInsertDup(BSTNode **r, int x) {
    if (*r == NULL) {
        *r = new BSTNode(x);
        return;
    }
    if (x < (*r)->item) {
        bstRInsertDup(&((*r)->left), x);
        (*r)->left->parent = *r;
    } else {
        bstRInsertDup(&((*r)->right), x);
        (*r)->right->parent = *r;
    }
}

inline void bstDestroyNodes(BSTNode *r) {
    BSTNode *cur = r;
    while (cur != NULL) {
        if (cur->left != NULL) {
            BSTNode *nxt = cur->left;
            cur->left = NULL;
            cur = nxt;
        } else if (cur->right != NULL) {
            BSTNode *nxt = cur->right;
            cur->right = NULL;
            cur = nxt;
        } else {
            BSTNode *p = cur->parent;
            delete cur;
            cur = p;
        }
    }
}

class BST {
private:
    BSTNode *root;
    int sz;

    int nodeHeight(BSTNode *n) const {
        if (n == NULL) return -1;
        int lh = nodeHeight(n->left);
        int rh = nodeHeight(n->right);
        return 1 + (lh > rh ? lh : rh);
    }

    BSTNode *cloneSubtree(BSTNode *n, BSTNode *p) const {
        if (n == NULL) return NULL;
        BSTNode *copy = new BSTNode(n->item);
        copy->parent = p;
        copy->left = cloneSubtree(n->left, copy);
        copy->right = cloneSubtree(n->right, copy);
        return copy;
    }

public:
    BST() {
        root = NULL;
        sz = 0;
    }

    BST(const BST &other) {
        root = cloneSubtree(other.root, NULL);
        sz = other.sz;
    }

    BST &operator=(const BST &other) {
        if (this == &other) return *this;
        clear();
        root = cloneSubtree(other.root, NULL);
        sz = other.sz;
        return *this;
    }

    ~BST() {
        clear();
    }

    void clear() {
        bstDestroyNodes(root);
        root = NULL;
        sz = 0;
    }

    bool insert(int x) {
        if (root == NULL) {
            root = new BSTNode(x);
            sz = 1;
            return true;
        }
        BSTNode *cur = root;
        BSTNode *prev = NULL;
        while (cur != NULL) {
            if (x == cur->item) return false;
            prev = cur;
            if (x < cur->item) cur = cur->left;
            else cur = cur->right;
        }
        BSTNode *n = new BSTNode(x);
        n->parent = prev;
        if (x < prev->item) prev->left = n;
        else prev->right = n;
        sz++;
        return true;
    }

    BSTNode *findNode(int x) const {
        BSTNode *cur = root;
        while (cur != NULL) {
            if (x == cur->item) return cur;
            if (x < cur->item) cur = cur->left;
            else cur = cur->right;
        }
        return NULL;
    }

    bool search(int x) const {
        return findNode(x) != NULL;
    }

    int searchProbes(int x, int &probes) const {
        probes = 0;
        BSTNode *cur = root;
        while (cur != NULL) {
            probes++;
            if (x == cur->item) return 1;
            if (x < cur->item) cur = cur->left;
            else cur = cur->right;
        }
        return 0;
    }

    bool remove(int x) {
        BSTNode *z = findNode(x);
        if (z == NULL) return false;

        if (z->left != NULL && z->right != NULL) {
            BSTNode *succ = z->right;
            while (succ->left != NULL) succ = succ->left;
            z->item = succ->item;
            z = succ;
        }

        BSTNode *child = (z->left != NULL) ? z->left : z->right;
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
        return true;
    }

    int minimum() const {
        if (root == NULL) return INT_MIN;
        BSTNode *cur = root;
        while (cur->left != NULL) cur = cur->left;
        return cur->item;
    }

    int maximum() const {
        if (root == NULL) return INT_MIN;
        BSTNode *cur = root;
        while (cur->right != NULL) cur = cur->right;
        return cur->item;
    }

    BSTNode *successorNode(BSTNode *n) const {
        if (n == NULL) return NULL;
        if (n->right != NULL) {
            BSTNode *cur = n->right;
            while (cur->left != NULL) cur = cur->left;
            return cur;
        }
        BSTNode *p = n->parent;
        while (p != NULL && n == p->right) {
            n = p;
            p = p->parent;
        }
        return p;
    }

    BSTNode *predecessorNode(BSTNode *n) const {
        if (n == NULL) return NULL;
        if (n->left != NULL) {
            BSTNode *cur = n->left;
            while (cur->right != NULL) cur = cur->right;
            return cur;
        }
        BSTNode *p = n->parent;
        while (p != NULL && n == p->left) {
            n = p;
            p = p->parent;
        }
        return p;
    }

    int successor(int x, bool &ok) const {
        BSTNode *s = successorNode(findNode(x));
        if (s == NULL) {
            ok = false;
            return x;
        }
        ok = true;
        return s->item;
    }

    int predecessor(int x, bool &ok) const {
        BSTNode *p = predecessorNode(findNode(x));
        if (p == NULL) {
            ok = false;
            return x;
        }
        ok = true;
        return p->item;
    }

    bool ancestor(int a, int b) const {
        if (a == b) return false;
        BSTNode *cur = findNode(a);
        if (cur == NULL) return false;
        while (cur != NULL) {
            if (cur->item == b) return true;
            if (b < cur->item) cur = cur->left;
            else cur = cur->right;
        }
        return false;
    }

    bool descendant(int a, int b) const {
        return ancestor(b, a);
    }

    int height() const { return nodeHeight(root); }
    int getSize() const { return sz; }
    bool isEmpty() const { return sz == 0; }
    BSTNode *rootPtr() const { return root; }
};

#endif
