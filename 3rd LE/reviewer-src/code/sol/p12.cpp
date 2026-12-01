// Augmented BST maintaining subtreeSize for O(h) kthSmallest and rankOf.
class OrderStatBST {
private:
    struct OSNode {
        int item;
        int sz;
        OSNode *left;
        OSNode *right;
        OSNode *parent;
        OSNode(int x) : item(x), sz(1), left(NULL), right(NULL), parent(NULL) {}
    };

    OSNode *root;

    int nodeSz(OSNode *n) { return n == NULL ? 0 : n->sz; }

    void pullUp(OSNode *n) {
        while (n != NULL) {
            n->sz = 1 + nodeSz(n->left) + nodeSz(n->right);
            n = n->parent;
        }
    }

public:
    OrderStatBST() : root(NULL) {}

    ~OrderStatBST() {
        OSNode *cur = root;
        while (cur != NULL) {
            if (cur->left != NULL) {
                OSNode *nxt = cur->left;
                cur->left = NULL;
                cur = nxt;
            } else if (cur->right != NULL) {
                OSNode *nxt = cur->right;
                cur->right = NULL;
                cur = nxt;
            } else {
                OSNode *p = cur->parent;
                delete cur;
                cur = p;
            }
        }
        root = NULL;
    }

    bool insert(int x) {
        if (root == NULL) {
            root = new OSNode(x);
            return true;
        }
        OSNode *cur = root;
        OSNode *prev = NULL;
        while (cur != NULL) {
            if (x == cur->item) return false;
            prev = cur;
            cur = (x < cur->item) ? cur->left : cur->right;
        }
        OSNode *n = new OSNode(x);
        n->parent = prev;
        if (x < prev->item) prev->left = n;
        else prev->right = n;
        pullUp(prev);
        return true;
    }

    bool remove(int x) {
        OSNode *z = root;
        while (z != NULL && z->item != x) {
            z = (x < z->item) ? z->left : z->right;
        }
        if (z == NULL) return false;

        if (z->left != NULL && z->right != NULL) {
            OSNode *succ = z->right;
            while (succ->left != NULL) succ = succ->left;
            z->item = succ->item;
            z = succ;
        }

        OSNode *p = z->parent;
        OSNode *child = (z->left != NULL) ? z->left : z->right;
        if (child != NULL) child->parent = p;
        if (p == NULL) root = child;
        else if (p->left == z) p->left = child;
        else p->right = child;
        delete z;
        pullUp(p);
        return true;
    }

    // 1-indexed k-th smallest in O(h) time.
    int kthSmallest(int k) {
        if (k < 1 || k > nodeSz(root)) return INT_MIN;
        OSNode *cur = root;
        while (cur != NULL) {
            int leftCnt = nodeSz(cur->left);
            if (k == leftCnt + 1) return cur->item;
            if (k <= leftCnt) cur = cur->left;
            else {
                k -= leftCnt + 1;
                cur = cur->right;
            }
        }
        return INT_MIN;
    }

    // Number of stored keys strictly less than x in O(h) time.
    int rankOf(int x) {
        int less = 0;
        OSNode *cur = root;
        while (cur != NULL) {
            if (x <= cur->item) {
                cur = cur->left;
            } else {
                less += 1 + nodeSz(cur->left);
                cur = cur->right;
            }
        }
        return less;
    }

    int getSize() { return nodeSz(root); }
};
