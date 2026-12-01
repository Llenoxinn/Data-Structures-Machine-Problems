// Extended BST-Chained HashTable (hash.cpp style):
// direct iterative BST destruction without remove(), longestBucket(),
// countRange(lo, hi), and mergeFrom(other).
class ExtendedBSTHashTable {
private:
    static const int MAXB = 11;
    BSTNode *buckets[MAXB];
    int size;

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

    int countNodes(BSTNode *r) {
        if (r == NULL) return 0;
        return 1 + countNodes(r->left) + countNodes(r->right);
    }

    int countRangeSub(BSTNode *r, int lo, int hi) {
        if (r == NULL) return 0;
        if (r->item < lo) return countRangeSub(r->right, lo, hi);
        if (r->item > hi) return countRangeSub(r->left, lo, hi);
        return 1 + countRangeSub(r->left, lo, hi) + countRangeSub(r->right, lo, hi);
    }

    void mergeRec(BSTNode *r) {
        if (r == NULL) return;
        insert(r->item);
        mergeRec(r->left);
        mergeRec(r->right);
    }

public:
    ExtendedBSTHashTable() : size(0) {
        for (int i = 0; i < MAXB; i++) buckets[i] = NULL;
    }

    ~ExtendedBSTHashTable() {
        for (int i = 0; i < MAXB; i++) {
            destroyIter(buckets[i]);
            buckets[i] = NULL;
        }
        size = 0;
    }

    bool insert(int x) {
        int b = hashMod(x, MAXB);
        if (buckets[b] == NULL) {
            buckets[b] = new BSTNode(x);
            size++;
            return true;
        }
        BSTNode *cur = buckets[b], *prev = NULL;
        while (cur != NULL) {
            if (x == cur->item) return false;
            prev = cur;
            cur = (x < cur->item) ? cur->left : cur->right;
        }
        BSTNode *n = new BSTNode(x);
        n->parent = prev;
        if (x < prev->item) prev->left = n;
        else prev->right = n;
        size++;
        return true;
    }

    bool search(int x) {
        int b = hashMod(x, MAXB);
        BSTNode *cur = buckets[b];
        while (cur != NULL) {
            if (x == cur->item) return true;
            cur = (x < cur->item) ? cur->left : cur->right;
        }
        return false;
    }

    int longestBucket() {
        int best = 0;
        for (int i = 0; i < MAXB; i++) {
            int cnt = countNodes(buckets[i]);
            if (cnt > best) best = cnt;
        }
        return best;
    }

    int countRange(int lo, int hi) {
        if (lo > hi) return 0;
        int total = 0;
        for (int i = 0; i < MAXB; i++) {
            total += countRangeSub(buckets[i], lo, hi);
        }
        return total;
    }

    void mergeFrom(ExtendedBSTHashTable &other) {
        for (int i = 0; i < MAXB; i++) {
            mergeRec(other.buckets[i]);
        }
    }

    int getSize() { return size; }
};
