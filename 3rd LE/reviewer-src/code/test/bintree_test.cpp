#include "../lib/testutil.h"
#include "../lib/bintree.h"
#include "../sol/p01.cpp"
#include "../sol/p02.cpp"
#include "../sol/p03.cpp"
#include "../sol/p04.cpp"
#include "../sol/p05.cpp"
#include "../sol/p06.cpp"
#include "../sol/p07.cpp"

int main() {
    long base = g_live_blocks;

    // P01 & P02 & P03: structural counts, mirror/invert, diameter
    {
        CHECK(treeHeightRec(NULL) == -1 && treeHeightBFS(NULL) == -1);
        CHECK(treeCountRec(NULL) == 0 && treeCountBFS(NULL) == 0);
        CHECK(treeDiameter(NULL) == 0);

        BTNode *a = NULL;
        for (int i = 1; i <= 7; i++) btInsertLevel(&a, i);
        CHECK(treeHeightRec(a) == 2 && treeHeightBFS(a) == 2);
        CHECK(treeCountRec(a) == 7 && treeCountBFS(a) == 7);
        CHECK(treeLeafCountRec(a) == 4 && treeLeafCountBFS(a) == 4);
        CHECK(treeInternalCountRec(a) == 3);
        CHECK(treeDiameter(a) == 4);

        BTNode *sym = new BTNode(1);
        sym->left = new BTNode(2);
        sym->right = new BTNode(2);
        sym->left->left = new BTNode(3);
        sym->right->right = new BTNode(3);
        CHECK(isSymmetricTree(sym));
        invertBinaryTree(sym);
        CHECK(isSymmetricTree(sym));
        sym->left->left->item = 99;
        CHECK(!isSymmetricTree(sym));

        BTNode *b = NULL;
        for (int i = 1; i <= 7; i++) btInsertLevel(&b, i);
        CHECK(isSameTree(a, b));
        invertBinaryTree(b);
        CHECK(!isSameTree(a, b));
        invertBinaryTree(b);
        CHECK(isSameTree(a, b));

        btDestroy(a);
        btDestroy(b);
        btDestroy(sym);
    }
    CHECK(g_live_blocks == base);

    // Randomized P01 BFS vs Rec checks
    for (int it = 0; it < 50; it++) {
        long b0 = g_live_blocks;
        int n = rnd(40);
        BTNode *r = NULL;
        for (int i = 0; i < n; i++) btInsertLevel(&r, rnd(100));
        CHECK(treeHeightRec(r) == treeHeightBFS(r));
        CHECK(treeCountRec(r) == treeCountBFS(r));
        CHECK(treeLeafCountRec(r) == treeLeafCountBFS(r));
        CHECK(treeCountRec(r) == treeLeafCountRec(r) + treeInternalCountRec(r));
        btDestroy(r);
        CHECK(g_live_blocks == b0);
    }

    // P04 & P05: levelSums, zigzagLevelOrder, buildFromPreIn
    {
        int pre[] = {3, 9, 20, 15, 7};
        int in[]  = {9, 3, 15, 20, 7};
        BTNode *r = buildFromPreIn(pre, in, 5);
        long long sums[10];
        int lv = levelSums(r, sums);
        CHECK(lv == 3 && sums[0] == 3 && sums[1] == 29 && sums[2] == 22);

        int zz[10];
        int cnt = zigzagLevelOrder(r, zz);
        int exp[5] = {3, 20, 9, 15, 7};
        CHECK(cnt == 5 && arraysEqual(zz, exp, 5));
        CHECK(r->right->left->parent == r->right);
        btDestroy(r);
    }
    CHECK(g_live_blocks == base);

    // P06: ExprTree MP 10 + parenthesized expressions
    {
        ExprTree et;
        et.parse("8+3*4-6/2");
        CHECK(et.eval() == 17);
        CHECK(et.prefix() == "- + 8 * 3 4 / 6 2");
        CHECK(et.postfix() == "8 3 4 * + 6 2 / -");

        et.parse("100/2/5/5/2*100");
        CHECK(et.eval() == 100);

        et.parse("(10+2)*(8-3)/2");
        CHECK(et.eval() == 30);
    }
    CHECK(g_live_blocks == base);

    // P07: lcaBinaryTree & maxPathSum
    {
        BTNode *r = new BTNode(-10);
        r->left = new BTNode(9);
        r->right = new BTNode(20);
        r->right->left = new BTNode(15);
        r->right->right = new BTNode(7);
        CHECK(maxPathSum(r) == 42);
        CHECK(lcaBinaryTree(r, 15, 7) == r->right);
        CHECK(lcaBinaryTree(r, 9, 7) == r);
        CHECK(lcaBinaryTree(r, 20, 7) == r->right);
        CHECK(lcaBinaryTree(r, 9, 999) == NULL);

        BTNode *neg = new BTNode(-3);
        neg->left = new BTNode(-5);
        neg->right = new BTNode(-2);
        CHECK(maxPathSum(neg) == -2);

        btDestroy(r);
        btDestroy(neg);
    }
    CHECK(g_live_blocks == base);

    DONE();
}
