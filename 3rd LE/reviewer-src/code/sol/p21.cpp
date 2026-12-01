// Floor, Ceiling, and Closest Value queries on BSTNode,
// plus a non-destructive pure-ADT Closest Value solver on BST.
int bstFloor(BSTNode *r, int target, bool &ok) {
    ok = false;
    int ans = INT_MIN;
    while (r != NULL) {
        if (r->item == target) {
            ok = true;
            return r->item;
        }
        if (r->item < target) {
            ans = r->item;
            ok = true;
            r = r->right;
        } else {
            r = r->left;
        }
    }
    return ans;
}

int bstCeil(BSTNode *r, int target, bool &ok) {
    ok = false;
    int ans = INT_MAX;
    while (r != NULL) {
        if (r->item == target) {
            ok = true;
            return r->item;
        }
        if (r->item > target) {
            ans = r->item;
            ok = true;
            r = r->left;
        } else {
            r = r->right;
        }
    }
    return ans;
}

int bstClosestValue(BSTNode *r, int target) {
    int best = r->item;
    BSTNode *cur = r;
    while (cur != NULL) {
        long long dCur = (long long)cur->item - target;
        if (dCur < 0) dCur = -dCur;
        long long dBest = (long long)best - target;
        if (dBest < 0) dBest = -dBest;
        if (dCur < dBest || (dCur == dBest && cur->item < best)) {
            best = cur->item;
        }
        if (target < cur->item) cur = cur->left;
        else if (target > cur->item) cur = cur->right;
        else return cur->item;
    }
    return best;
}

// Part 2 Black-Box ADT version (non-destructive using only BST + Queue).
int adtClosestValue(BST &t, int target) {
    queue<int> restore;
    bool haveBest = false;
    int best = 0;
    while (!t.isEmpty()) {
        int x = t.minimum();
        t.remove(x);
        restore.push(x);
        if (!haveBest) {
            best = x;
            haveBest = true;
        } else {
            long long dx = (long long)x - target;
            if (dx < 0) dx = -dx;
            long long db = (long long)best - target;
            if (db < 0) db = -db;
            if (dx < db || (dx == db && x < best)) best = x;
        }
    }
    while (!restore.empty()) {
        t.insert(restore.front());
        restore.pop();
    }
    return best;
}
