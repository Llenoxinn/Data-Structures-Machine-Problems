#include "../lib/testutil.h"
#include "../lib/bintree.h"
#include "../lib/heap.h"
#include "../sol/p22.cpp"
#include "../sol/p23.cpp"
#include "../sol/p24.cpp"
#include "../sol/p25.cpp"
#include "../sol/p26.cpp"
#include "../sol/p27.cpp"
#include "../sol/p28.cpp"

int main() {
    long base = g_live_blocks;

    // P22: 0-indexed MP 13 + binary tree Min-Heap completeness/order check
    {
        int good[] = {5, 10, 8, 15, 20, 9};
        int bad[]  = {5, 14, 8, 11, 20, 9};
        CHECK(isMinHeapArr(good, 6));
        CHECK(!isMinHeapArr(bad, 6));

        BTNode *bt = NULL;
        for (int i = 0; i < 6; i++) btInsertLevel(&bt, good[i]);
        CHECK(isBinaryTreeMinHeap(bt));
        // Create structural gap (right child without left child -> invalid complete tree!)
        BTNode *gap = new BTNode(5);
        gap->right = new BTNode(10);
        CHECK(!isBinaryTreeMinHeap(gap));
        btDestroy(bt);
        btDestroy(gap);
    }
    CHECK(g_live_blocks == base);

    // P23: UniqueMinHeap::insertNoDuplicates & Floyd buildHeap
    {
        UniqueMinHeap uh;
        CHECK(uh.insertNoDuplicates(20));
        CHECK(!uh.insertNoDuplicates(20));
        CHECK(uh.insertNoDuplicates(10));
        CHECK(uh.insertNoDuplicates(30));
        CHECK(!uh.insertNoDuplicates(10));
        CHECK(uh.getSize() == 3 && uh.isValidMinHeap());
        CHECK(uh.extractMin() == 10 && uh.extractMin() == 20 && uh.extractMin() == 30);

        int arr[] = {9, 5, 6, 2, 3, 7, 1, 4, 8};
        uh.floydBuildMinHeap(arr, 9);
        CHECK(uh.getSize() == 9 && uh.isValidMinHeap());
        CHECK(uh.extractMin() == 1);
    }

    // P24: FlexibleMinHeap randomized deleteAt & changeKey (both up and down percolation!)
    for (int it = 0; it < 30; it++) {
        FlexibleMinHeap fh;
        int model[80], mn = 0;
        for (int op = 0; op < 80; op++) {
            int action = rnd(3);
            if (action == 0 && mn < 70) {
                int v = rnd(100) - 50;
                CHECK(fh.insert(v));
                model[mn++] = v;
            } else if (action == 1 && mn > 0) {
                int idx1 = 1 + rnd(mn);
                int deadVal = fh.keyAt(idx1);
                CHECK(fh.deleteAt(idx1));
                for (int i = 0; i < mn; i++) {
                    if (model[i] == deadVal) { model[i] = model[--mn]; break; }
                }
            } else if (mn > 0) {
                int idx1 = 1 + rnd(mn);
                int oldVal = fh.keyAt(idx1);
                int newVal = rnd(120) - 60;
                CHECK(fh.changeKey(idx1, newVal));
                for (int i = 0; i < mn; i++) {
                    if (model[i] == oldVal) { model[i] = newVal; break; }
                }
            }
            CHECK(fh.getSize() == mn && fh.isValid());
            if (mn > 0) {
                int expMin = model[0];
                for (int i = 1; i < mn; i++) if (model[i] < expMin) expMin = model[i];
                CHECK(fh.getMin() == expMin);
            }
        }
    }

    // P25: DualHeap full shared capacity (beyond CAP/2 on one side!)
    {
        DualHeap dh;
        for (int i = 0; i < 200; i++) CHECK(dh.insert(1, 300 - i));
        for (int i = 0; i < 56; i++) CHECK(dh.insert(2, i));
        CHECK(!dh.insert(1, 999)); // total = 256 -> full
        CHECK(dh.getSize(1) == 200 && dh.getSize(2) == 56);
        CHECK(dh.extract(1) == 101 && dh.extract(2) == 55);
        CHECK(dh.insert(2, 777) && dh.extract(2) == 777);
    }

    // P26: heapSortAscending / Descending / convertMinToMaxHeap
    for (int it = 0; it < 40; it++) {
        int n = 1 + rnd(40), a[40], b[40], c[40], ref[40];
        for (int i = 0; i < n; i++) {
            a[i] = b[i] = c[i] = ref[i] = rnd(100) - 50;
        }
        insertionSortAsc(ref, n);
        heapSortAscending(a, n);
        heapSortDescending(b, n);
        CHECK(arraysEqual(a, ref, n));
        CHECK(isSortedDesc(b, n));
        convertMinToMaxHeap(c, n);
        for (int i = 0; i <= n / 2 - 1; i++) {
            if (2 * i + 1 < n) CHECK(c[i] >= c[2 * i + 1]);
            if (2 * i + 2 < n) CHECK(c[i] >= c[2 * i + 2]);
        }
    }

    // P27 & P28: ADT kthSmallestPreserve, removeHeapDuplicates, ropes, nearlySorted, StreamMedian
    {
        MinHeap h;
        int vals[] = {9, 3, 5, 3, 7, 1, 9};
        for (int i = 0; i < 7; i++) h.insert(vals[i]);
        CHECK(kthSmallestPreserve(h, 1) == 1 && kthSmallestPreserve(h, 4) == 5);
        CHECK(h.getSize() == 7);
        removeHeapDuplicates(h);
        CHECK(h.getSize() == 5);
        CHECK(h.extractMin() == 1 && h.extractMin() == 3 && h.extractMin() == 5 &&
              h.extractMin() == 7 && h.extractMin() == 9);

        int ropes[4] = {4, 3, 2, 6};
        CHECK(minCostConnectRopes(ropes, 4) == 29);

        int ns[7] = {6, 5, 3, 2, 8, 10, 9};
        int exp[7] = {2, 3, 5, 6, 8, 9, 10};
        sortNearlySorted(ns, 7, 3);
        CHECK(arraysEqual(ns, exp, 7));
    }

    for (int it = 0; it < 40; it++) {
        StreamMedian sm;
        int a[40];
        int n = 1 + rnd(35);
        for (int i = 0; i < n; i++) {
            int x = rnd(100) - 50;
            a[i] = x;
            sm.addNumber(x);
            insertionSortAsc(a, i + 1);
            double expMed = ((i + 1) % 2 == 1)
                                ? (double)a[i / 2]
                                : ((double)a[i / 2] + (double)a[i / 2 + 1]) / 2.0;
            double got = sm.getMedian();
            CHECK(got - expMed < 1e-9 && expMed - got < 1e-9);
        }
    }

    DONE();
}
