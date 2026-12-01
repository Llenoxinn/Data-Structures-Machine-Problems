// libs: listings/hash_ops.cpp
int main() {
    int k1[7] = {0}, s1[7] = {0};
    int k2[7] = {0}, s2[7] = {0};
    int ins[] = {5, 12, 19, 6}; // 5%7=5, 12%7=5->6, 19%7=5->0 (wrap!), 6%7=6->1
    for (int i = 0; i < 4; i++) {
        lpProbeInsert(k1, s1, 7, ins[i]);
        lpProbeInsert(k2, s2, 7, ins[i]);
    }

    // Buggy delete(12): sets state[6] = 0 (EMPTY)
    int pos1 = lpProbeSearch(k1, s1, 7, 12);
    s1[pos1] = 0;
    // Correct delete(12): sets state[6] = 2 (DELETED tombstone)
    lpRemoveTombstone(k2, s2, 7, 12);

    printf("after erase(12): broken search(19)=%d, broken search(6)=%d\n",
           lpProbeSearch(k1, s1, 7, 19), lpProbeSearch(k1, s1, 7, 6));
    printf("after erase(12): fixed  search(19)=%d, fixed  search(6)=%d\n",
           lpProbeSearch(k2, s2, 7, 19), lpProbeSearch(k2, s2, 7, 6));

    // Reusing tombstone slot when inserting 26 (26%7 = 5 -> first tombstone at 6)
    lpProbeInsert(k2, s2, 7, 26);
    printf("after ins(26) in fixed: search(26)=%d\n", lpProbeSearch(k2, s2, 7, 26));
    return 0;
}
