// libs: listings/hash_ops.cpp
int main() {
    int negs[3] = {-8, -22, -1};
    for (int i = 0; i < 3; i++) {
        int raw = negs[i] % 11;
        int safe = hashModSafe(negs[i], 11);
        printf("x=%3d: raw%%11=%3d safe%%11=%d\n", negs[i], raw, safe);
    }

    int keys[13] = {0}, state[13] = {0};
    int ins[] = {12, 25, 38, 13, 0, -1}; // mod 13: 12, 12->0, 12->1, 0->2, 0->3, 12->4!
    for (int i = 0; i < 6; i++) {
        lpProbeInsert(keys, state, 13, ins[i]);
        printf("ins %2d -> slot %d\n", ins[i], lpProbeSearch(keys, state, 13, ins[i]));
    }
    return 0;
}
