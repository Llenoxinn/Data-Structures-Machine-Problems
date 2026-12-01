// MP 12 style parent-linked AVL with comparison-counted search
// plus sorted-array to minimum-height BST builder.
class MP12AVL {
private:
    AVLNode *root;

    int h(AVLNode *n) { return n == NULL ? -1 : n->height; }

    void fixH(AVLNode *n) {
        int lh = h(n->left), rh = h(n->right);
        n->height = 1 + (lh > rh ? lh : rh);
    }

    void rotL(AVLNode *n) {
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
    }

    void rotR(AVLNode *n) {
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
    }

public:
    MP12AVL() : root(NULL) {}

    ~MP12AVL() {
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
    }

    void insert(int x) {
        if (root == NULL) {
            root = new AVLNode(x);
            return;
        }
        AVLNode *cur = root, *prev = NULL;
        while (cur != NULL) {
            prev = cur;
            cur = (x < cur->item) ? cur->left : cur->right;
        }
        AVLNode *n = new AVLNode(x);
        n->parent = prev;
        if (x < prev->item) prev->left = n;
        else prev->right = n;

        cur = prev;
        while (cur != NULL) {
            fixH(cur);
            int bf = h(cur->right) - h(cur->left);
            if (bf > 1) {
                if (h(cur->right->right) < h(cur->right->left)) rotR(cur->right);
                rotL(cur);
                break;
            }
            if (bf < -1) {
                if (h(cur->left->left) < h(cur->left->right)) rotL(cur->left);
                rotR(cur);
                break;
            }
            cur = cur->parent;
        }
    }

    int search(int x, int &probes) {
        probes = 0;
        AVLNode *cur = root;
        while (cur != NULL) {
            probes++;
            if (cur->item == x) return 1;
            cur = (x < cur->item) ? cur->left : cur->right;
        }
        return 0;
    }

    AVLNode *rootPtr() { return root; }
};

BTNode *buildSortedRec(int a[], int lo, int hi, BTNode *parent) {
    if (lo > hi) return NULL;
    int mid = lo + (hi - lo) / 2;
    BTNode *n = new BTNode(a[mid]);
    n->parent = parent;
    n->left = buildSortedRec(a, lo, mid - 1, n);
    n->right = buildSortedRec(a, mid + 1, hi, n);
    return n;
}

BTNode *sortedArrayToBalancedBST(int a[], int n) {
    return buildSortedRec(a, 0, n - 1, NULL);
}
