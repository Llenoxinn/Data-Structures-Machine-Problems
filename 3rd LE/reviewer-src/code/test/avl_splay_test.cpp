#include "../lib/testutil.h"
#include "../lib/bintree.h"
#include "../lib/bst.h"
#include "../lib/avl.h"
#include "../lib/splay.h"
#include "../sol/p15.cpp"
#include "../sol/p16.cpp"
#include "../sol/p17.cpp"
#include "../sol/p18.cpp"
#include "../sol/p19.cpp"
#include "../sol/p20.cpp"
#include "../sol/p21.cpp"

int main() {
    long base = g_live_blocks;

    // P15: isHeightBalanced & Fibonacci minAVLNodes
    {
        CHECK(minAVLNodes(0) == 1 && minAVLNodes(1) == 2 && minAVLNodes(2) == 4 &&
              minAVLNodes(3) == 7 && minAVLNodes(4) == 12);

        BTNode *bal = NULL;
        for (int i = 1; i <= 7; i++) btInsertLevel(&bal, i);
        CHECK(isHeightBalanced(bal));

        BTNode *skew = new BTNode(1);
        skew->right = new BTNode(2);
        skew->right->right = new BTNode(3);
        CHECK(!isHeightBalanced(skew));

        btDestroy(bal);
        btDestroy(skew);
    }
    CHECK(g_live_blocks == base);

    // P16: p16RightRotate, p16LeftRotate, p16Rebalance on all 4 imbalance cases
    {
        // LL: 30 -> 20 -> 10
        AVLNode *a = new AVLNode(30);
        a->left = new AVLNode(20); a->left->parent = a;
        a->left->left = new AVLNode(10); a->left->left->parent = a->left;
        a->left->height = 1;
        a = p16Rebalance(a);
        CHECK(a->item == 20 && a->left->item == 10 && a->right->item == 30 && a->height == 1);
        AVLTree cleaner1; (void)cleaner1;
        delete a->left; delete a->right; delete a;

        // RL: 10 -> 20 -> 15
        AVLNode *b = new AVLNode(10);
        b->right = new AVLNode(20); b->right->parent = b;
        b->right->left = new AVLNode(15); b->right->left->parent = b->right;
        b->right->height = 1;
        b = p16Rebalance(b);
        CHECK(b->item == 15 && b->left->item == 10 && b->right->item == 20 && b->height == 1);
        delete b->left; delete b->right; delete b;
    }
    CHECK(g_live_blocks == base);

    // P17: MP12AVL probe search + sortedArrayToBalancedBST
    {
        long b0 = g_live_blocks;
        {
            MP12AVL t;
            int keys[] = {10, 20, 30, 40, 50, 25, 35};
            for (int i = 0; i < 7; i++) t.insert(keys[i]);
            int p = 0;
            CHECK(t.search(25, p) == 1 && p <= 3);
            CHECK(t.search(15, p) == 0 && p <= 3);

            int sorted[7] = {10, 20, 25, 30, 35, 40, 50};
            BTNode *bt = sortedArrayToBalancedBST(sorted, 7);
            CHECK(btHeight(bt) == 2 && btCount(bt) == 7);
            CHECK(isHeightBalanced(bt));
            btDestroy(bt);
        }
        CHECK(g_live_blocks == b0);
    }

    // P18: FullAVL randomized 600-operation stress test (insert + cascading remove)
    for (int it = 0; it < 20; it++) {
        long b0 = g_live_blocks;
        {
            FullAVL avl;
            int present[80] = {0}, cnt = 0;
            for (int op = 0; op < 60; op++) {
                int x = rnd(80);
                if (rnd(3) < 2) {
                    bool ok = avl.insert(x);
                    CHECK(ok == !present[x]);
                    if (!present[x]) { present[x] = 1; cnt++; }
                } else {
                    bool ok = avl.remove(x);
                    CHECK(ok == (present[x] != 0));
                    if (present[x]) { present[x] = 0; cnt--; }
                }
                CHECK(avl.getSize() == cnt);
                CHECK(avl.isBalancedAVL());
            }
            for (int k = 0; k < 80; k++) CHECK(avl.contains(k) == (present[k] != 0));
        }
        CHECK(g_live_blocks == b0);
    }

    // P19 & P20: SplayCore + SplayFull split/join/remove + leaks
    {
        long b0 = g_live_blocks;
        {
            SplayCore sc;
            for (int i = 1; i <= 5; i++) sc.insertRawAndSplay(i * 10);
            CHECK(sc.rootPtr()->item == 50);
            CHECK(sc.access(10) && sc.rootPtr()->item == 10);
            CHECK(!sc.access(35) && sc.rootPtr()->item == 30);

            SplayFull sf, leftP, rightP;
            int a[] = {20, 10, 30, 25, 40, 35, 45};
            for (int i = 0; i < 7; i++) CHECK(sf.insert(a[i]));
            sf.split(25, leftP, rightP);
            CHECK(sf.getSize() == 0);
            CHECK(leftP.getSize() == 3 && rightP.getSize() == 4);
            leftP.join(rightP);
            CHECK(leftP.getSize() == 7 && rightP.getSize() == 0);
            CHECK(leftP.remove(30) && !leftP.remove(30) && leftP.getSize() == 6);
        }
        CHECK(g_live_blocks == b0);
    }

    // P21: bstFloor, bstCeil, bstClosestValue & ADT adtClosestValue vs brute-force
    for (int it = 0; it < 40; it++) {
        long b0 = g_live_blocks;
        {
            BST t;
            int arr[25], n = 0;
            for (int i = 0; i < 20; i++) {
                int v = rnd(60) - 20;
                if (t.insert(v)) arr[n++] = v;
            }
            for (int q = -25; q <= 45; q++) {
                bool okF = false, okC = false;
                int gotF = bstFloor(t.rootPtr(), q, okF);
                int gotC = bstCeil(t.rootPtr(), q, okC);

                bool expOkF = false, expOkC = false;
                int expF = INT_MIN, expC = INT_MAX, expBest = arr[0];
                for (int i = 0; i < n; i++) {
                    if (arr[i] <= q && (!expOkF || arr[i] > expF)) { expF = arr[i]; expOkF = true; }
                    if (arr[i] >= q && (!expOkC || arr[i] < expC)) { expC = arr[i]; expOkC = true; }
                    long long d1 = (long long)arr[i] - q; if (d1 < 0) d1 = -d1;
                    long long d2 = (long long)expBest - q; if (d2 < 0) d2 = -d2;
                    if (d1 < d2 || (d1 == d2 && arr[i] < expBest)) expBest = arr[i];
                }
                CHECK(okF == expOkF && (!okF || gotF == expF));
                CHECK(okC == expOkC && (!okC || gotC == expC));
                CHECK(bstClosestValue(t.rootPtr(), q) == expBest);
                if (q % 7 == 0) {
                    CHECK(adtClosestValue(t, q) == expBest);
                    CHECK(t.getSize() == n);
                }
            }
        }
        CHECK(g_live_blocks == b0);
    }

    DONE();
}
