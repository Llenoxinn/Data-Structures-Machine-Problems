// Part 1 Implementation: unique-key insert without search(),
// plus iterative O(1)-space destructor without remove() or recursion.
class NoDupBST {
private:
    BSTNode *root;
    int size;

public:
    NoDupBST() {
        root = NULL;
        size = 0;
    }

    ~NoDupBST() {
        BSTNode *cur = root;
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
        root = NULL;
        size = 0;
    }

    bool insertUnique(int x) {
        if (root == NULL) {
            root = new BSTNode(x);
            size = 1;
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
        size++;
        return true;
    }

    bool contains(int x) {
        BSTNode *cur = root;
        while (cur != NULL) {
            if (x == cur->item) return true;
            cur = (x < cur->item) ? cur->left : cur->right;
        }
        return false;
    }

    int getSize() { return size; }
    BSTNode *rootPtr() { return root; }
};
