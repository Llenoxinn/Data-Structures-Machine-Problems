// Sorted Singly-Linked Chaining HashTable:
// single-pass sorted insert without search(), direct destructor without remove().
class SortedChainTable {
private:
    static const int MAXB = 11;
    ChainNode *table[MAXB];
    int size;

public:
    SortedChainTable() : size(0) {
        for (int i = 0; i < MAXB; i++) table[i] = NULL;
    }

    ~SortedChainTable() {
        for (int i = 0; i < MAXB; i++) {
            ChainNode *cur = table[i];
            while (cur != NULL) {
                ChainNode *nxt = cur->next;
                delete cur;
                cur = nxt;
            }
            table[i] = NULL;
        }
        size = 0;
    }

    bool insert(int x) {
        int b = hashMod(x, MAXB);
        ChainNode *cur = table[b];
        ChainNode *prev = NULL;
        while (cur != NULL && cur->data < x) {
            prev = cur;
            cur = cur->next;
        }
        if (cur != NULL && cur->data == x) return false; // duplicate

        ChainNode *n = new ChainNode(x);
        n->next = cur;
        if (prev == NULL) table[b] = n;
        else prev->next = n;
        size++;
        return true;
    }

    bool search(int x) {
        int b = hashMod(x, MAXB);
        ChainNode *cur = table[b];
        while (cur != NULL && cur->data <= x) {
            if (cur->data == x) return true;
            cur = cur->next;
        }
        return false;
    }

    bool remove(int x) {
        int b = hashMod(x, MAXB);
        ChainNode *cur = table[b];
        ChainNode *prev = NULL;
        while (cur != NULL && cur->data < x) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == NULL || cur->data != x) return false;
        if (prev == NULL) table[b] = cur->next;
        else prev->next = cur->next;
        delete cur;
        size--;
        return true;
    }

    int getSize() { return size; }
    int bucketCount() { return MAXB; }
    ChainNode *bucketHead(int b) { return table[b]; }
};
