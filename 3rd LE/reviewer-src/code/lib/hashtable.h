#ifndef THIRD_LE_HASHTABLE_H
#define THIRD_LE_HASHTABLE_H

#include "bst.h"

inline int hashMod(int x, int m) {
    int r = x % m;
    return (r < 0) ? r + m : r;
}

class LinearProbeTable {
private:
    static const int MAX_CAP = 1024;
    static const int ST_EMPTY = 0;
    static const int ST_OCCUPIED = 1;
    static const int ST_DELETED = 2;

    int keys[MAX_CAP];
    int state[MAX_CAP];
    int cap;
    int sz;

public:
    LinearProbeTable(int c = 13) {
        if (c < 1) c = 1;
        if (c > MAX_CAP) c = MAX_CAP;
        cap = c;
        sz = 0;
        for (int i = 0; i < cap; i++) {
            keys[i] = 0;
            state[i] = ST_EMPTY;
        }
    }

    bool searchProbes(int x, int &probes) const {
        probes = 0;
        int start = hashMod(x, cap);
        for (int step = 0; step < cap; step++) {
            int idx = (start + step) % cap;
            probes++;
            if (state[idx] == ST_EMPTY) return false;
            if (state[idx] == ST_OCCUPIED && keys[idx] == x) return true;
        }
        return false;
    }

    bool search(int x) const {
        int dummy = 0;
        return searchProbes(x, dummy);
    }

    bool insert(int x) {
        int start = hashMod(x, cap);
        int firstDel = -1;
        for (int step = 0; step < cap; step++) {
            int idx = (start + step) % cap;
            if (state[idx] == ST_OCCUPIED) {
                if (keys[idx] == x) return false;
            } else if (state[idx] == ST_DELETED) {
                if (firstDel == -1) firstDel = idx;
            } else {
                int target = (firstDel != -1) ? firstDel : idx;
                keys[target] = x;
                state[target] = ST_OCCUPIED;
                sz++;
                return true;
            }
        }
        if (firstDel != -1) {
            keys[firstDel] = x;
            state[firstDel] = ST_OCCUPIED;
            sz++;
            return true;
        }
        return false;
    }

    bool remove(int x) {
        int start = hashMod(x, cap);
        for (int step = 0; step < cap; step++) {
            int idx = (start + step) % cap;
            if (state[idx] == ST_EMPTY) return false;
            if (state[idx] == ST_OCCUPIED && keys[idx] == x) {
                state[idx] = ST_DELETED;
                sz--;
                return true;
            }
        }
        return false;
    }

    int getSize() const { return sz; }
    bool isEmpty() const { return sz == 0; }
    int capacity() const { return cap; }
    int slotState(int i) const { return state[i]; }
    int slotKey(int i) const { return keys[i]; }
};

struct ChainNode {
    int data;
    ChainNode *next;
    ChainNode(int d) {
        data = d;
        next = NULL;
    }
};

class ChainingHashTable {
private:
    static const int MAX_CAP = 1024;
    ChainNode *buckets[MAX_CAP];
    int cap;
    int sz;

    void copyFrom(const ChainingHashTable &other) {
        cap = other.cap;
        sz = other.sz;
        for (int i = 0; i < cap; i++) {
            buckets[i] = NULL;
            ChainNode *src = other.buckets[i];
            ChainNode *tail = NULL;
            while (src != NULL) {
                ChainNode *n = new ChainNode(src->data);
                if (tail == NULL) buckets[i] = n;
                else tail->next = n;
                tail = n;
                src = src->next;
            }
        }
    }

public:
    ChainingHashTable(int c = 11) {
        if (c < 1) c = 1;
        if (c > MAX_CAP) c = MAX_CAP;
        cap = c;
        sz = 0;
        for (int i = 0; i < cap; i++) buckets[i] = NULL;
    }

    ChainingHashTable(const ChainingHashTable &other) {
        copyFrom(other);
    }

    ChainingHashTable &operator=(const ChainingHashTable &other) {
        if (this == &other) return *this;
        clear();
        copyFrom(other);
        return *this;
    }

    ~ChainingHashTable() {
        clear();
    }

    void clear() {
        for (int i = 0; i < cap; i++) {
            ChainNode *cur = buckets[i];
            while (cur != NULL) {
                ChainNode *nxt = cur->next;
                delete cur;
                cur = nxt;
            }
            buckets[i] = NULL;
        }
        sz = 0;
    }

    bool search(int x) const {
        int b = hashMod(x, cap);
        ChainNode *cur = buckets[b];
        while (cur != NULL) {
            if (cur->data == x) return true;
            cur = cur->next;
        }
        return false;
    }

    bool insert(int x) {
        int b = hashMod(x, cap);
        ChainNode *cur = buckets[b];
        while (cur != NULL) {
            if (cur->data == x) return false;
            cur = cur->next;
        }
        ChainNode *n = new ChainNode(x);
        n->next = buckets[b];
        buckets[b] = n;
        sz++;
        return true;
    }

    bool remove(int x) {
        int b = hashMod(x, cap);
        ChainNode *cur = buckets[b];
        ChainNode *prev = NULL;
        while (cur != NULL) {
            if (cur->data == x) {
                if (prev == NULL) buckets[b] = cur->next;
                else prev->next = cur->next;
                delete cur;
                sz--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    int bucketLength(int b) const {
        int cnt = 0;
        ChainNode *cur = buckets[b];
        while (cur != NULL) {
            cnt++;
            cur = cur->next;
        }
        return cnt;
    }

    int getSize() const { return sz; }
    bool isEmpty() const { return sz == 0; }
    int capacity() const { return cap; }
};

class BSTHashTable {
private:
    static const int BUCKETS = 11;
    BST *table[BUCKETS];
    int sz;

public:
    BSTHashTable() {
        sz = 0;
        for (int i = 0; i < BUCKETS; i++) table[i] = new BST();
    }

    BSTHashTable(const BSTHashTable &other) {
        sz = other.sz;
        for (int i = 0; i < BUCKETS; i++) table[i] = new BST(*(other.table[i]));
    }

    BSTHashTable &operator=(const BSTHashTable &other) {
        if (this == &other) return *this;
        sz = other.sz;
        for (int i = 0; i < BUCKETS; i++) {
            *(table[i]) = *(other.table[i]);
        }
        return *this;
    }

    ~BSTHashTable() {
        for (int i = 0; i < BUCKETS; i++) delete table[i];
    }

    bool search(int x) const {
        return table[hashMod(x, BUCKETS)]->search(x);
    }

    bool insert(int x) {
        if (table[hashMod(x, BUCKETS)]->insert(x)) {
            sz++;
            return true;
        }
        return false;
    }

    bool remove(int x) {
        if (table[hashMod(x, BUCKETS)]->remove(x)) {
            sz--;
            return true;
        }
        return false;
    }

    int getSize() const { return sz; }
    bool isEmpty() const { return sz == 0; }
    int capacity() const { return BUCKETS; }
    BSTNode *bucketRoot(int i) const { return table[i]->rootPtr(); }
};

class HashMap {
private:
    static const int CAP = 2053;
    static const int ST_EMPTY = 0;
    static const int ST_OCCUPIED = 1;
    static const int ST_DELETED = 2;

    int keys[CAP];
    int vals[CAP];
    int state[CAP];
    int sz;

public:
    HashMap() {
        sz = 0;
        for (int i = 0; i < CAP; i++) {
            keys[i] = 0;
            vals[i] = 0;
            state[i] = ST_EMPTY;
        }
    }

    bool put(int k, int v) {
        int start = hashMod(k, CAP);
        int firstDel = -1;
        for (int step = 0; step < CAP; step++) {
            int idx = (start + step) % CAP;
            if (state[idx] == ST_OCCUPIED) {
                if (keys[idx] == k) {
                    vals[idx] = v;
                    return true;
                }
            } else if (state[idx] == ST_DELETED) {
                if (firstDel == -1) firstDel = idx;
            } else {
                int target = (firstDel != -1) ? firstDel : idx;
                keys[target] = k;
                vals[target] = v;
                state[target] = ST_OCCUPIED;
                sz++;
                return true;
            }
        }
        if (firstDel != -1) {
            keys[firstDel] = k;
            vals[firstDel] = v;
            state[firstDel] = ST_OCCUPIED;
            sz++;
            return true;
        }
        return false;
    }

    bool containsKey(int k) const {
        int start = hashMod(k, CAP);
        for (int step = 0; step < CAP; step++) {
            int idx = (start + step) % CAP;
            if (state[idx] == ST_EMPTY) return false;
            if (state[idx] == ST_OCCUPIED && keys[idx] == k) return true;
        }
        return false;
    }

    int get(int k) const {
        int start = hashMod(k, CAP);
        for (int step = 0; step < CAP; step++) {
            int idx = (start + step) % CAP;
            if (state[idx] == ST_EMPTY) return 0;
            if (state[idx] == ST_OCCUPIED && keys[idx] == k) return vals[idx];
        }
        return 0;
    }

    bool remove(int k) {
        int start = hashMod(k, CAP);
        for (int step = 0; step < CAP; step++) {
            int idx = (start + step) % CAP;
            if (state[idx] == ST_EMPTY) return false;
            if (state[idx] == ST_OCCUPIED && keys[idx] == k) {
                state[idx] = ST_DELETED;
                sz--;
                return true;
            }
        }
        return false;
    }

    int getSize() const { return sz; }
    bool isEmpty() const { return sz == 0; }
};

#endif
