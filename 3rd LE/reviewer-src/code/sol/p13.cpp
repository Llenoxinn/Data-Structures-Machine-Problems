// Part 2 Black-Box ADT-only solutions (using only BST public ops + queue).
int rangeExtract(BST &t, int lo, int hi, int out[]) {
    queue<int> restore;
    int count = 0;
    while (!t.isEmpty()) {
        int mn = t.minimum();
        t.remove(mn);
        restore.push(mn);
        if (mn >= lo && mn <= hi) {
            out[count++] = mn;
        }
    }
    while (!restore.empty()) {
        t.insert(restore.front());
        restore.pop();
    }
    return count;
}

bool hasSameElements(BST &a, BST &b) {
    if (a.getSize() != b.getSize()) return false;
    queue<int> qA, qB;
    bool equal = true;
    while (!a.isEmpty() && !b.isEmpty()) {
        int ma = a.minimum();
        int mb = b.minimum();
        a.remove(ma);
        b.remove(mb);
        qA.push(ma);
        qB.push(mb);
        if (ma != mb) {
            equal = false;
            break;
        }
    }
    while (!qA.empty()) {
        a.insert(qA.front());
        qA.pop();
    }
    while (!qB.empty()) {
        b.insert(qB.front());
        qB.pop();
    }
    return equal;
}
