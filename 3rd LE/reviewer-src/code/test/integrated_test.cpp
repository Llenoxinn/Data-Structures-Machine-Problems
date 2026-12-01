#include "../lib/testutil.h"
#include "../lib/bst.h"
#include "../lib/heap.h"
#include "../lib/hashtable.h"
#include "../sol/p36.cpp"
#include "../sol/p37.cpp"
#include "../sol/p38.cpp"
#include "../sol/p39.cpp"
#include "../sol/p40.cpp"
#include "../sol/p41.cpp"
#include "../sol/p42.cpp"

int main() {
    long base = g_live_blocks;

    // P36: ExtendedBSTHashTable longestBucket, countRange, mergeFrom, zero leaks
    {
        long b0 = g_live_blocks;
        {
            ExtendedBSTHashTable h1, h2;
            int a1[] = {11, 22, 33, 44, 5, 16};
            int a2[] = {22, 55, 7, 18};
            for (int i = 0; i < 6; i++) h1.insert(a1[i]);
            for (int i = 0; i < 4; i++) h2.insert(a2[i]);

            CHECK(h1.longestBucket() == 4); // bucket 0 has 11,22,33,44
            CHECK(h1.countRange(10, 35) == 4); // 11,16,22,33
            h1.mergeFrom(h2);
            CHECK(h1.getSize() == 9);
            CHECK(h1.search(55) && h1.search(7) && h1.search(18));
        }
        CHECK(g_live_blocks == b0);
    }

    // P37: topKFrequent (HashMap + size-k Min-Heap)
    {
        int a[] = {5, 1, 5, 2, 5, 1, 3, 1, 1, 4};
        int out[3];
        int got = topKFrequent(a, 10, 2, out);
        CHECK(got == 2 && out[0] == 1 && out[1] == 5);
    }

    // P38: mergeKSortedArrays (tuple Min-Heap)
    {
        int arrs[3][64] = {
            {1, 4, 7, 10},
            {2, 3, 8},
            {0, 5, 6, 9, 11}
        };
        int sz[3] = {4, 3, 5};
        int out[20];
        int n = mergeKSortedArrays(arrs, sz, 3, out);
        CHECK(n == 12 && isSortedAsc(out, 12));
        for (int i = 0; i < 12; i++) CHECK(out[i] == i);
    }

    // P39: bstToMinHeapInPlace & mergeTwoMaxHeaps
    {
        long b0 = g_live_blocks;
        {
            BST t;
            int completeBST[] = {4, 2, 6, 1, 3, 5, 7};
            for (int i = 0; i < 7; i++) t.insert(completeBST[i]);
            bstToMinHeapInPlace(t.rootPtr());
            // Preorder of [1..7] placed into complete shape -> min-heap root=1, L=2(3,4), R=5(6,7)
            BSTNode *r = t.rootPtr();
            CHECK(r->item == 1 && r->left->item == 2 && r->right->item == 5);
            CHECK(r->left->left->item == 3 && r->left->right->item == 4);
            CHECK(r->right->left->item == 6 && r->right->right->item == 7);
        }
        CHECK(g_live_blocks == b0);

        int h1[4] = {10, 5, 6, 2};
        int h2[3] = {12, 7, 9};
        int out[7];
        int n = mergeTwoMaxHeaps(h1, 4, h2, 3, out);
        CHECK(n == 7);
        for (int i = 0; i <= n / 2 - 1; i++) {
            if (2 * i + 1 < n) CHECK(out[i] >= out[2 * i + 1]);
            if (2 * i + 2 < n) CHECK(out[i] >= out[2 * i + 2]);
        }
    }

    // P40: longestConsecutiveSequence & isContiguousRange(BST)
    {
        int seq[] = {100, 4, 200, 1, 3, 2, 2};
        CHECK(longestConsecutiveSequence(seq, 7) == 4);

        BST t1, t2;
        int c1[] = {12, 10, 14, 11, 13};
        int c2[] = {12, 10, 15, 11, 13};
        for (int i = 0; i < 5; i++) { t1.insert(c1[i]); t2.insert(c2[i]); }
        CHECK(isContiguousRange(t1));
        CHECK(!isContiguousRange(t2));
        CHECK(t1.getSize() == 5 && t2.getSize() == 5);
    }

    // P41: TrackedMinHeap & MinMaxBag randomized oracle checks
    for (int it = 0; it < 25; it++) {
        MinMaxBag bag;
        int model[60], mn = 0;
        for (int op = 0; op < 60; op++) {
            int act = rnd(3);
            if (act == 0 || mn == 0) {
                int v = rnd(80) - 40;
                bag.insert(v);
                model[mn++] = v;
            } else if (act == 1) {
                int expMin = model[0], pos = 0;
                for (int i = 1; i < mn; i++) if (model[i] < expMin) { expMin = model[i]; pos = i; }
                CHECK(bag.popMin() == expMin);
                model[pos] = model[--mn];
            } else {
                int expMax = model[0], pos = 0;
                for (int i = 1; i < mn; i++) if (model[i] > expMax) { expMax = model[i]; pos = i; }
                CHECK(bag.popMax() == expMax);
                model[pos] = model[--mn];
            }
            if (mn > 0) {
                int expMin = model[0], expMax = model[0];
                for (int i = 1; i < mn; i++) {
                    if (model[i] < expMin) expMin = model[i];
                    if (model[i] > expMax) expMax = model[i];
                }
                CHECK(bag.getMin() == expMin && bag.getMax() == expMax);
            }
            CHECK(bag.size() == mn);
        }
    }
    for (int it = 0; it < 20; it++) {
        TrackedMinHeap tm;
        int model[60], mn = 0;
        for (int op = 0; op < 60; op++) {
            if (rnd(3) < 2 || mn == 0) {
                int v = rnd(80) - 40;
                tm.insert(v);
                model[mn++] = v;
            } else {
                int expMin = model[0], pos = 0;
                for (int i = 1; i < mn; i++) if (model[i] < expMin) { expMin = model[i]; pos = i; }
                CHECK(tm.extractMin() == expMin);
                model[pos] = model[--mn];
            }
            CHECK(tm.getSize() == mn);
            if (mn > 0) {
                int expMin = model[0], expMax = model[0];
                long long expSum = 0;
                for (int i = 0; i < mn; i++) {
                    if (model[i] < expMin) expMin = model[i];
                    if (model[i] > expMax) expMax = model[i];
                    expSum += model[i];
                }
                CHECK(tm.getMin() == expMin && tm.getMax() == expMax && tm.getSum() == expSum);
            }
        }
    }

    // P42: RandomizedSet & LRUCache
    {
        long b0 = g_live_blocks;
        {
            RandomizedSet rs;
            CHECK(rs.insert(10) && !rs.insert(10) && rs.insert(20) && rs.insert(30));
            CHECK(rs.remove(20) && !rs.remove(20) && rs.getSize() == 2);
            for (int i = 0; i < 20; i++) {
                int r = rs.getRandom();
                CHECK(r == 10 || r == 30);
            }

            LRUCache lru(2);
            lru.put(1, 100);
            lru.put(2, 200);
            CHECK(lru.get(1) == 100);
            lru.put(3, 300); // evicts key 2
            CHECK(lru.get(2) == -1);
            lru.put(4, 400); // evicts key 1
            CHECK(lru.get(1) == -1 && lru.get(3) == 300 && lru.get(4) == 400);
            lru.put(3, 333);
            CHECK(lru.get(3) == 333);
        }
        CHECK(g_live_blocks == b0);
    }
    CHECK(g_live_blocks == base);

    DONE();
}
