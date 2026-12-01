#include "../lib/testutil.h"
#include "../lib/bst.h"
#include "../sol/p08.cpp"
#include "../sol/p09.cpp"
#include "../sol/p10.cpp"
#include "../sol/p11.cpp"
#include "../sol/p12.cpp"
#include "../sol/p13.cpp"
#include "../sol/p14.cpp"

int main() {
    long base = g_live_blocks;

    // P08: NoDupBST insertUnique + O(1) iterative destructor leak test
    for (int it = 0; it < 30; it++) {
        long b0 = g_live_blocks;
        {
            NoDupBST t;
            int seen[50] = {0}, cnt = 0;
            for (int op = 0; op < 80; op++) {
                int x = rnd(50);
                bool ok = t.insertUnique(x);
                CHECK(ok == (seen[x] == 0));
                if (!seen[x]) {
                    seen[x] = 1;
                    cnt++;
                }
                CHECK(t.getSize() == cnt);
                CHECK(isValidBST(t.rootPtr()));
            }
            for (int k = 0; k < 50; k++) {
                CHECK(t.contains(k) == (seen[k] != 0));
            }
        }
        CHECK(g_live_blocks == b0);
    }

    // P09: isValidBST invalid subtree trap (20 in right subtree of 10? no, 5 in right of 10!)
    {
        BSTNode *bad = new BSTNode(10);
        bad->left = new BSTNode(5);
        bad->right = new BSTNode(15);
        bad->right->left = new BSTNode(8); // < 10 -> invalid!
        bad->left->parent = bad;
        bad->right->parent = bad;
        bad->right->left->parent = bad->right;
        CHECK(!isValidBST(bad));
        bstDestroyNodes(bad);
    }
    CHECK(g_live_blocks == base);

    // P10 & P11: MP 11 lineage + safeBstRemove 3-case & leaks
    {
        BSTNode *raw = NULL;
        int vals[] = {20, 10, 30, 5, 15, 25, 35};
        for (int i = 0; i < 7; i++) bstRInsertDup(&raw, vals[i]);
        CHECK(bstIsAncestor(raw, 20, 15));
        CHECK(!bstIsAncestor(raw, 20, 20));
        CHECK(bstIsDescendant(raw, 35, 30));
        bool ok = false;
        CHECK(bstInorderSuccessor(raw, 15, ok) == 20 && ok);
        bstInorderSuccessor(raw, 35, ok);
        CHECK(!ok);
        CHECK(bstInorderPredecessor(raw, 20, ok) == 15 && ok);
        bstInorderPredecessor(raw, 5, ok);
        CHECK(!ok);

        CHECK(safeBstRemove(&raw, 5));   // leaf
        CHECK(safeBstRemove(&raw, 10));  // one child
        CHECK(safeBstRemove(&raw, 20));  // two children (root)
        CHECK(!safeBstRemove(&raw, 999));
        CHECK(isValidBST(raw));
        bstDestroyNodes(raw);
    }
    CHECK(g_live_blocks == base);

    // P12: OrderStatBST randomized kthSmallest and rankOf against sorted oracle
    for (int it = 0; it < 30; it++) {
        long b0 = g_live_blocks;
        {
            OrderStatBST os;
            int present[60] = {0};
            for (int op = 0; op < 120; op++) {
                int x = rnd(60);
                if (rnd(3) < 2) {
                    CHECK(os.insert(x) == !present[x]);
                    present[x] = 1;
                } else {
                    CHECK(os.remove(x) == (present[x] != 0));
                    present[x] = 0;
                }
                int sorted[60], sn = 0;
                for (int k = 0; k < 60; k++) {
                    if (present[k]) sorted[sn++] = k;
                }
                CHECK(os.getSize() == sn);
                for (int k = 1; k <= sn; k++) {
                    CHECK(os.kthSmallest(k) == sorted[k - 1]);
                    CHECK(os.rankOf(sorted[k - 1]) == k - 1);
                }
                CHECK(os.kthSmallest(0) == INT_MIN);
                CHECK(os.kthSmallest(sn + 1) == INT_MIN);
            }
        }
        CHECK(g_live_blocks == b0);
    }

    // P13: ADT-only rangeExtract & hasSameElements (must preserve input BSTs)
    {
        BST t;
        int ins[] = {15, 4, 22, 8, 12, 30, 19};
        for (int i = 0; i < 7; i++) t.insert(ins[i]);
        int out[10];
        int cnt = rangeExtract(t, 8, 20, out);
        int exp[4] = {8, 12, 15, 19};
        CHECK(cnt == 4 && arraysEqual(out, exp, 4));
        CHECK(t.getSize() == 7);
        for (int i = 0; i < 7; i++) CHECK(t.search(ins[i]));

        BST a, b, c;
        int ordA[] = {20, 10, 30, 5, 15};
        int ordB[] = {5, 15, 10, 30, 20};
        int ordC[] = {20, 10, 30, 5, 16};
        for (int i = 0; i < 5; i++) {
            a.insert(ordA[i]);
            b.insert(ordB[i]);
            c.insert(ordC[i]);
        }
        CHECK(hasSameElements(a, b));
        CHECK(!hasSameElements(a, c));
        CHECK(a.getSize() == 5 && b.getSize() == 5 && c.getSize() == 5);
        for (int i = 0; i < 5; i++) {
            CHECK(a.search(ordA[i]) && b.search(ordB[i]) && c.search(ordC[i]));
        }
    }
    CHECK(g_live_blocks == base);

    // P14: DualBST & recoverSwappedBST
    {
        long b0 = g_live_blocks;
        {
            DualBST db;
            db.insert(1, 50); db.insert(1, 20); db.insert(1, 70);
            db.insert(2, 100); db.insert(2, 10); db.insert(2, 60);
            CHECK(db.getSize(1) == 3 && db.getSize(2) == 3);
            CHECK(db.extractMin(1) == 20 && db.extractMin(1) == 50);
            CHECK(db.extractMin(2) == 10 && db.extractMin(2) == 60);
            CHECK(db.getSize(1) == 1 && db.getSize(2) == 1);
        }
        CHECK(g_live_blocks == b0);

        BSTNode *r = NULL;
        int good[] = {40, 20, 60, 10, 30, 50, 70};
        for (int i = 0; i < 7; i++) bstRInsertDup(&r, good[i]);
        // Swap root 40 with 10
        int tmp = r->item;
        r->item = r->left->left->item;
        r->left->left->item = tmp;
        CHECK(!isValidBST(r));
        recoverSwappedBST(r);
        CHECK(isValidBST(r));
        bstDestroyNodes(r);
    }
    CHECK(g_live_blocks == base);

    DONE();
}
