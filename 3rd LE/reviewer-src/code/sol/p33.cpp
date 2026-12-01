// Two independent HashTables sharing ONE flat array (no MAX/2 hard partition).
class DualHashTable {
private:
    static const int CAP = 127;
    int keys[CAP];
    int owner[CAP]; // 1 or 2
    int state[CAP]; // 0 = EMPTY, 1 = OCCUPIED, 2 = DELETED
    int size1;
    int size2;

    int home(int tableIndex, int data) {
        long long mixed = (long long)data + (long long)tableIndex * 131LL;
        int r = (int)(mixed % CAP);
        return (r < 0) ? r + CAP : r;
    }

public:
    DualHashTable() : size1(0), size2(0) {
        for (int i = 0; i < CAP; i++) {
            keys[i] = 0;
            owner[i] = 0;
            state[i] = 0;
        }
    }

    bool search(int tableIndex, int data) {
        if (tableIndex != 1 && tableIndex != 2) return false;
        int h = home(tableIndex, data);
        for (int step = 0; step < CAP; step++) {
            int idx = (h + step) % CAP;
            if (state[idx] == 0) return false;
            if (state[idx] == 1 && owner[idx] == tableIndex && keys[idx] == data) {
                return true;
            }
        }
        return false;
    }

    bool insert(int tableIndex, int data) {
        if (tableIndex != 1 && tableIndex != 2) return false;
        int h = home(tableIndex, data);
        int firstDel = -1;
        for (int step = 0; step < CAP; step++) {
            int idx = (h + step) % CAP;
            if (state[idx] == 1) {
                if (owner[idx] == tableIndex && keys[idx] == data) return false;
            } else if (state[idx] == 2) {
                if (firstDel == -1) firstDel = idx;
            } else {
                int target = (firstDel != -1) ? firstDel : idx;
                keys[target] = data;
                owner[target] = tableIndex;
                state[target] = 1;
                if (tableIndex == 1) size1++;
                else size2++;
                return true;
            }
        }
        if (firstDel != -1) {
            keys[firstDel] = data;
            owner[firstDel] = tableIndex;
            state[firstDel] = 1;
            if (tableIndex == 1) size1++;
            else size2++;
            return true;
        }
        return false;
    }

    bool remove(int tableIndex, int data) {
        if (tableIndex != 1 && tableIndex != 2) return false;
        int h = home(tableIndex, data);
        for (int step = 0; step < CAP; step++) {
            int idx = (h + step) % CAP;
            if (state[idx] == 0) return false;
            if (state[idx] == 1 && owner[idx] == tableIndex && keys[idx] == data) {
                state[idx] = 2;
                if (tableIndex == 1) size1--;
                else size2--;
                return true;
            }
        }
        return false;
    }

    int getSize(int tableIndex) {
        if (tableIndex == 1) return size1;
        if (tableIndex == 2) return size2;
        return 0;
    }

    int capacity() { return CAP; }
};
