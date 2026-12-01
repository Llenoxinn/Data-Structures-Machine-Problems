#include "../lib/testutil.h"
#include "../lib/bintree.h"
#include "../lib/bst.h"
#include "../lib/avl.h"
#include "../lib/splay.h"
#include "../lib/heap.h"
#include "../lib/hashtable.h"
#include "../listings/bintree_ops.cpp"
#include "../listings/bst_ops.cpp"
#include "../listings/avl_ops.cpp"
#include "../listings/splay_ops.cpp"
#include "../listings/heap_ops.cpp"
#include "../listings/hash_ops.cpp"

int main() {
    long base = g_live_blocks;

    // 1. Expression tree & binary tree helper leak + eval checks
    {
        ExprNode *e1 = exprBuild("8+3*4-6/2");
        CHECK(exprEval(e1) == 17);
        exprDestroy(e1);

        ExprNode *e2 = exprBuild("100/2/5/5/2*100");
        CHECK(exprEval(e2) == 100);
        exprDestroy(e2);

        BTNode *bt = NULL;
        for (int i = 1; i <= 15; i++) btInsertLevel(&bt, i);
        CHECK(btCount(bt) == 15 && btHeight(bt) == 3);
        btDestroy(bt);
    }
    CHECK(g_live_blocks == base);

    // 2. Randomized BST & AVL differential checks against model array
    for (int it = 0; it < 40; it++) {
        long b0 = g_live_blocks;
        {
            BST bst;
            AVLTree avl;
            SplayTree spl;
            int present[80] = {0};

            for (int op = 0; op < 150; op++) {
                int x = rnd(80);
                if (rnd(3) < 2) {
                    bool insB = bst.insert(x);
                    bool insA = avl.insert(x);
                    bool insS = spl.insert(x);
                    CHECK(insB == !present[x]);
                    CHECK(insA == !present[x]);
                    CHECK(insS == !present[x]);
                    present[x] = 1;
                } else {
                    bool remB = bst.remove(x);
                    bool remA = avl.remove(x);
                    bool remS = spl.remove(x);
                    CHECK(remB == (present[x] != 0));
                    CHECK(remA == (present[x] != 0));
                    CHECK(remS == (present[x] != 0));
                    present[x] = 0;
                }
                CHECK(avl.isValidAVL());
                CHECK(spl.isValidBST());
                CHECK(bst.getSize() == avl.getSize() && avl.getSize() == spl.getSize());
            }
            for (int k = 0; k < 80; k++) {
                CHECK(bst.search(k) == (present[k] != 0));
                CHECK(avl.search(k) == (present[k] != 0));
                CHECK(spl.search(k) == (present[k] != 0));
            }
        }
        CHECK(g_live_blocks == b0);
    }

    // 3. Raw bst_ops / avl_ops / splay_ops listings checks
    {
        BSTNode *raw = NULL;
        int vals[] = {50, 25, 80, 10, 36, 91, 84};
        for (int i = 0; i < 7; i++) bstRInsertDup(&raw, vals[i]);
        CHECK(bstMin(raw)->item == 10 && bstMax(raw)->item == 91);
        CHECK(bstSuccessor(bstSearch(raw, 36))->item == 50);
        CHECK(bstRemoveNode(&raw, 50) && !bstSearch(raw, 50));
        bstDestroyNodes(raw);
    }
    CHECK(g_live_blocks == base);

    // 4. MinHeap / MaxHeap and heap_ops randomized sorting check
    for (int it = 0; it < 50; it++) {
        int n = 1 + rnd(40);
        int a[40], b[40], ref[40];
        MinHeap mh;
        MaxHeap xh;
        for (int i = 0; i < n; i++) {
            a[i] = rnd(100) - 50;
            b[i] = a[i];
            ref[i] = a[i];
            mh.insert(a[i]);
            xh.insert(a[i]);
            CHECK(mh.isValid() && xh.isValid());
        }
        insertionSortAsc(ref, n);
        heapSortAsc(a, n);
        heapSortDesc(b, n);
        CHECK(arraysEqual(a, ref, n));
        CHECK(isSortedDesc(b, n));
        for (int i = 0; i < n; i++) {
            CHECK(mh.extractMin() == ref[i]);
            CHECK(xh.extractMax() == ref[n - 1 - i]);
        }
        CHECK(mh.isEmpty() && xh.isEmpty());
    }

    // 5. HashTable variants & hash_ops backward-shift vs tombstone check
    for (int it = 0; it < 40; it++) {
        long b0 = g_live_blocks;
        {
            LinearProbeTable lp(29);
            ChainingHashTable ch(17);
            BSTHashTable bh;
            HashMap hm;
            int kS[29] = {0}, sS[29] = {0};
            int model[60] = {0};

            for (int op = 0; op < 120; op++) {
                int k = rnd(60) - 30;
                int mIdx = k + 30;
                if (rnd(3) < 2) {
                    if (lp.getSize() < 25) {
                        bool ok1 = lp.insert(k);
                        bool ok2 = ch.insert(k);
                        bool ok3 = bh.insert(k);
                        hm.put(k, k * 2);
                        lpProbeInsert(kS, sS, 29, k);
                        CHECK(ok1 == !model[mIdx] && ok2 == !model[mIdx] && ok3 == !model[mIdx]);
                        model[mIdx] = 1;
                    }
                } else {
                    bool ok1 = lp.remove(k);
                    bool ok2 = ch.remove(k);
                    bool ok3 = bh.remove(k);
                    hm.remove(k);
                    lpRemoveShift(kS, sS, 29, k);
                    CHECK(ok1 == (model[mIdx] != 0) && ok2 == ok1 && ok3 == ok1);
                    model[mIdx] = 0;
                }
            }
            for (int i = 0; i < 60; i++) {
                int k = i - 30;
                CHECK(lp.search(k) == (model[i] != 0));
                CHECK(ch.search(k) == (model[i] != 0));
                CHECK(bh.search(k) == (model[i] != 0));
                CHECK((lpProbeSearch(kS, sS, 29, k) != -1) == (model[i] != 0));
                CHECK(hm.containsKey(k) == (model[i] != 0));
                if (model[i]) CHECK(hm.get(k) == k * 2);
            }
        }
        CHECK(g_live_blocks == b0);
    }

    DONE();
}
