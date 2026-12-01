// Dynamic Separate Chaining HashTable with zero-node-alloc pointer-transfer rehash.
int p32NextPrime(int start) {
    if (start <= 2) return 2;
    int cand = (start % 2 == 0) ? start + 1 : start;
    while (true) {
        bool prime = true;
        for (int d = 3; d * d <= cand; d += 2) {
            if (cand % d == 0) {
                prime = false;
                break;
            }
        }
        if (prime) return cand;
        cand += 2;
    }
}

class DynamicChainTable {
private:
    ChainNode **table;
    int cap;
    int size;

public:
    DynamicChainTable(int initialCap = 5) {
        cap = (initialCap < 2) ? 2 : initialCap;
        size = 0;
        table = new ChainNode *[cap];
        for (int i = 0; i < cap; i++) table[i] = NULL;
    }

    ~DynamicChainTable() {
        for (int i = 0; i < cap; i++) {
            ChainNode *cur = table[i];
            while (cur != NULL) {
                ChainNode *nxt = cur->next;
                delete cur;
                cur = nxt;
            }
        }
        delete[] table;
        table = NULL;
        size = 0;
    }

    // Relinks existing ChainNode* pointers directly into newCap buckets (zero new/delete of nodes).
    void rehash() {
        int oldCap = cap;
        ChainNode **oldTable = table;
        int newCap = p32NextPrime(2 * oldCap);

        ChainNode **newTable = new ChainNode *[newCap];
        for (int i = 0; i < newCap; i++) newTable[i] = NULL;

        for (int i = 0; i < oldCap; i++) {
            ChainNode *cur = oldTable[i];
            while (cur != NULL) {
                ChainNode *nxt = cur->next;
                int b = hashMod(cur->data, newCap);
                cur->next = newTable[b];
                newTable[b] = cur;
                cur = nxt;
            }
        }

        delete[] oldTable;
        table = newTable;
        cap = newCap;
    }

    bool insert(int x) {
        int b = hashMod(x, cap);
        ChainNode *cur = table[b];
        while (cur != NULL) {
            if (cur->data == x) return false;
            cur = cur->next;
        }
        if (10 * (size + 1) > 7 * cap) {
            rehash();
            b = hashMod(x, cap);
        }
        ChainNode *n = new ChainNode(x);
        n->next = table[b];
        table[b] = n;
        size++;
        return true;
    }

    bool search(int x) {
        int b = hashMod(x, cap);
        ChainNode *cur = table[b];
        while (cur != NULL) {
            if (cur->data == x) return true;
            cur = cur->next;
        }
        return false;
    }

    bool remove(int x) {
        int b = hashMod(x, cap);
        ChainNode *cur = table[b], *prev = NULL;
        while (cur != NULL) {
            if (cur->data == x) {
                if (prev == NULL) table[b] = cur->next;
                else prev->next = cur->next;
                delete cur;
                size--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    ChainNode *findNodePtr(int x) {
        int b = hashMod(x, cap);
        ChainNode *cur = table[b];
        while (cur != NULL) {
            if (cur->data == x) return cur;
            cur = cur->next;
        }
        return NULL;
    }

    int getSize() { return size; }
    int capacity() { return cap; }
};
