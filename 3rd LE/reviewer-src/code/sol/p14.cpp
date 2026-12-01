// DualBST managing two independent BSTs in one class + swapped-BST recovery.
class DualBST {
private:
    BSTNode *roots[2];
    int sizes[2];

    void destroyIter(BSTNode *r) {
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

public:
    DualBST() {
        roots[0] = roots[1] = NULL;
        sizes[0] = sizes[1] = 0;
    }

    ~DualBST() {
        destroyIter(roots[0]);
        destroyIter(roots[1]);
        roots[0] = roots[1] = NULL;
        sizes[0] = sizes[1] = 0;
    }

    bool insert(int treeIndex, int data) {
        if (treeIndex != 1 && treeIndex != 2) return false;
        int idx = treeIndex - 1;
        if (roots[idx] == NULL) {
            roots[idx] = new BSTNode(data);
            sizes[idx] = 1;
            return true;
        }
        BSTNode *cur = roots[idx];
        BSTNode *prev = NULL;
        while (cur != NULL) {
            if (data == cur->item) return false;
            prev = cur;
            cur = (data < cur->item) ? cur->left : cur->right;
        }
        BSTNode *n = new BSTNode(data);
        n->parent = prev;
        if (data < prev->item) prev->left = n;
        else prev->right = n;
        sizes[idx]++;
        return true;
    }

    int extractMin(int treeIndex) {
        if (treeIndex != 1 && treeIndex != 2) return INT_MIN;
        int idx = treeIndex - 1;
        if (roots[idx] == NULL) return INT_MIN;

        BSTNode *mn = roots[idx];
        while (mn->left != NULL) mn = mn->left;
        int val = mn->item;

        BSTNode *rc = mn->right;
        if (rc != NULL) rc->parent = mn->parent;
        if (mn->parent == NULL) roots[idx] = rc;
        else mn->parent->left = rc;

        delete mn;
        sizes[idx]--;
        return val;
    }

    int getSize(int treeIndex) {
        if (treeIndex != 1 && treeIndex != 2) return 0;
        return sizes[treeIndex - 1];
    }
};

void recoverInorder(BSTNode *cur, BSTNode *&prev, BSTNode *&first, BSTNode *&second) {
    if (cur == NULL) return;
    recoverInorder(cur->left, prev, first, second);
    if (prev != NULL && prev->item > cur->item) {
        if (first == NULL) first = prev;
        second = cur;
    }
    prev = cur;
    recoverInorder(cur->right, prev, first, second);
}

void recoverSwappedBST(BSTNode *root) {
    BSTNode *prev = NULL, *first = NULL, *second = NULL;
    recoverInorder(root, prev, first, second);
    if (first != NULL && second != NULL) {
        int tmp = first->item;
        first->item = second->item;
        second->item = tmp;
    }
}
