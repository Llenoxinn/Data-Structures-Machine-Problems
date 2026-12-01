// O(1) RandomizedSet and O(1) LRUCache using custom HashMap + array / sentinel DLL.
class RandomizedSet {
private:
    static const int CAP = 1024;
    int arr[CAP];
    int sz;
    HashMap indexOf;
    unsigned int rng;

public:
    RandomizedSet() : sz(0), rng(2463534242u) {}

    bool insert(int val) {
        if (sz >= CAP || indexOf.containsKey(val)) return false;
        arr[sz] = val;
        indexOf.put(val, sz);
        sz++;
        return true;
    }

    bool remove(int val) {
        if (!indexOf.containsKey(val)) return false;
        int idx = indexOf.get(val);
        int last = arr[sz - 1];
        arr[idx] = last;
        indexOf.put(last, idx);
        indexOf.remove(val);
        sz--;
        return true;
    }

    int getRandom() {
        if (sz == 0) return INT_MIN;
        rng = rng * 1664525u + 1013904223u;
        return arr[(int)((rng >> 16) % (unsigned)sz)];
    }

    bool contains(int val) { return indexOf.containsKey(val); }
    int getSize() { return sz; }
};

class LRUCache {
private:
    struct Entry {
        int key;
        int val;
        int prev;
        int next;
    };

    Entry *nodes; // index 0 = head sentinel, index 1 = tail sentinel, 2..cap+1 = data
    int cap;
    int count;
    HashMap slotOfKey;

    void unlink(int idx) {
        int p = nodes[idx].prev;
        int n = nodes[idx].next;
        nodes[p].next = n;
        nodes[n].prev = p;
    }

    void pushFront(int idx) {
        int first = nodes[0].next;
        nodes[idx].prev = 0;
        nodes[idx].next = first;
        nodes[0].next = idx;
        nodes[first].prev = idx;
    }

public:
    LRUCache(int capacity) {
        cap = (capacity < 1) ? 1 : capacity;
        count = 0;
        nodes = new Entry[cap + 2];
        nodes[0].prev = -1;
        nodes[0].next = 1;
        nodes[1].prev = 0;
        nodes[1].next = -1;
    }

    ~LRUCache() {
        delete[] nodes;
        nodes = NULL;
    }

    int get(int key) {
        if (!slotOfKey.containsKey(key)) return -1;
        int idx = slotOfKey.get(key);
        unlink(idx);
        pushFront(idx);
        return nodes[idx].val;
    }

    void put(int key, int value) {
        if (slotOfKey.containsKey(key)) {
            int idx = slotOfKey.get(key);
            nodes[idx].val = value;
            unlink(idx);
            pushFront(idx);
            return;
        }
        int idx;
        if (count < cap) {
            idx = count + 2;
            count++;
        } else {
            idx = nodes[1].prev; // LRU slot right before tail sentinel
            slotOfKey.remove(nodes[idx].key);
            unlink(idx);
        }
        nodes[idx].key = key;
        nodes[idx].val = value;
        slotOfKey.put(key, idx);
        pushFront(idx);
    }

    int getSize() { return count; }
};
