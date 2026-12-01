#include "../lib/testutil.h"
#include "../lib/bst.h"
#include "../lib/hashtable.h"
#include "../sol/p29.cpp"
#include "../sol/p30.cpp"
#include "../sol/p31.cpp"
#include "../sol/p32.cpp"
#include "../sol/p33.cpp"
#include "../sol/p34.cpp"
#include "../sol/p35.cpp"

int main() {
    long base = g_live_blocks;

    // P29: SortedChainTable sorted bucket invariant + zero leaks
    for (int it = 0; it < 25; it++) {
        long b0 = g_live_blocks;
        {
            SortedChainTable st;
            int model[60] = {0};
            for (int op = 0; op < 100; op++) {
                int x = rnd(60) - 30;
                int m = x + 30;
                if (rnd(3) < 2) {
                    CHECK(st.insert(x) == !model[m]);
                    model[m] = 1;
                } else {
                    CHECK(st.remove(x) == (model[m] != 0));
                    model[m] = 0;
                }
                for (int b = 0; b < st.bucketCount(); b++) {
                    ChainNode *c = st.bucketHead(b);
                    while (c != NULL && c->next != NULL) {
                        CHECK(c->data < c->next->data);
                        c = c->next;
                    }
                }
            }
            for (int i = 0; i < 60; i++) CHECK(st.search(i - 30) == (model[i] != 0));
        }
        CHECK(g_live_blocks == b0);
    }

    // P30 & P31: ShiftProbeTable (zero tombstones) and QuadDoubleTable vs LinearProbeTable
    for (int it = 0; it < 30; it++) {
        ShiftProbeTable sp(31);
        QuadDoubleTable qp(31, 7, false);
        QuadDoubleTable dh(31, 7, true);
        LinearProbeTable ref(31);
        int model[50] = {0};

        for (int op = 0; op < 100; op++) {
            int k = rnd(50) - 25;
            int m = k + 25;
            if (rnd(3) < 2) {
                if (ref.getSize() < 15) {
                    bool okR = ref.insert(k);
                    CHECK(sp.insert(k) == okR);
                    CHECK(qp.insert(k) == okR);
                    CHECK(dh.insert(k) == okR);
                    model[m] = 1;
                }
            } else {
                bool okR = ref.remove(k);
                CHECK(sp.remove(k) == okR);
                CHECK(qp.remove(k) == okR);
                CHECK(dh.remove(k) == okR);
                model[m] = 0;
            }
            CHECK(sp.getSize() == ref.getSize());
            CHECK(qp.getSize() == ref.getSize());
            CHECK(dh.getSize() == ref.getSize());
        }
        for (int i = 0; i < 50; i++) {
            int k = i - 25;
            CHECK(sp.search(k) == (model[i] != 0));
            CHECK(qp.search(k) == (model[i] != 0));
            CHECK(dh.search(k) == (model[i] != 0));
        }
    }

    // P32: DynamicChainTable zero-alloc rehash() pointer preservation & leak check
    {
        long b0 = g_live_blocks;
        {
            DynamicChainTable dt(5);
            dt.insert(10);
            dt.insert(15);
            dt.insert(20);
            ChainNode *ptr10 = dt.findNodePtr(10);
            ChainNode *ptr15 = dt.findNodePtr(15);
            ChainNode *ptr20 = dt.findNodePtr(20);
            CHECK(ptr10 != NULL && ptr15 != NULL && ptr20 != NULL);
            CHECK(dt.capacity() == 5);

            // 4th insert triggers rehash() -> 5 to 11, reusing SAME ChainNode* addresses!
            dt.insert(25);
            CHECK(dt.capacity() == 11 && dt.getSize() == 4);
            CHECK(dt.findNodePtr(10) == ptr10);
            CHECK(dt.findNodePtr(15) == ptr15);
            CHECK(dt.findNodePtr(20) == ptr20);
            for (int v = 100; v < 150; v++) CHECK(dt.insert(v));
            CHECK(dt.getSize() == 54 && dt.capacity() >= 47);
            for (int v = 100; v < 150; v++) CHECK(dt.search(v));
        }
        CHECK(g_live_blocks == b0);
    }

    // P33: DualHashTable shared capacity + independent key namespaces
    {
        DualHashTable dht;
        for (int i = 0; i < 100; i++) CHECK(dht.insert(1, i));
        for (int i = 0; i < 27; i++) CHECK(dht.insert(2, i)); // shares same 127 array
        CHECK(!dht.insert(1, 999));
        CHECK(dht.search(1, 5) && dht.search(2, 5));
        CHECK(dht.remove(1, 5));
        CHECK(!dht.search(1, 5) && dht.search(2, 5)); // removing from 1 preserves 2!
    }

    // P34 & P35: ADT-only Hashing apps
    {
        queue<int> q;
        int init[] = {4, 2, 7, 2, 4, 9, 5, 4};
        for (int i = 0; i < 8; i++) q.push(init[i]);
        keepStrictlyUnique(q);
        CHECK(q.size() == 3);
        CHECK(q.front() == 7); q.pop();
        CHECK(q.front() == 9); q.pop();
        CHECK(q.front() == 5); q.pop();

        CHECK(firstUniqueStream("aabcbd") == "a#bbcc");
        CHECK(firstUniqueStream("aabb") == "a#b#");

        int arr[] = {10, 12, 11, 15, 11, -3};
        CHECK(countMissingInRange(arr, 6, 10, 15) == 2);
        CHECK(hasPairSum(arr, 6, 27) && hasPairSum(arr, 6, 7) && !hasPairSum(arr, 6, 99));

        int subA[] = {11, 15, -3};
        int subB[] = {11, 99};
        CHECK(isSubsetADT(subA, 3, arr, 6));
        CHECK(!isSubsetADT(subB, 2, arr, 6));

        int sa[] = {1, 2, 3, -2, 2};
        CHECK(subarraySumEqualsK(sa, 5, 3) == 4); // [1,2], [3], [2,3,-2], [3,-2,2]

        for (int it = 0; it < 20; it++) {
            int n = 1 + rnd(20), a[20], k = rnd(11) - 5;
            for (int i = 0; i < n; i++) a[i] = rnd(9) - 4;
            int brute = 0;
            for (int i = 0; i < n; i++) {
                int s = 0;
                for (int j = i; j < n; j++) {
                    s += a[j];
                    if (s == k) brute++;
                }
            }
            CHECK(subarraySumEqualsK(a, n, k) == brute);
        }
    }
    CHECK(g_live_blocks == base);

    DONE();
}
