// libs: listings/hash_ops.cpp
void showSlots(const char *tag, int k[], int s[], int cap) {
    printf("%s", tag);
    for (int i = 0; i < cap; i++) {
        if (s[i] == 0) printf(" _");
        else if (s[i] == 2) printf(" X");
        else printf(" %d", k[i]);
    }
    printf("\n");
}

int main() {
    int kT[7] = {0}, sT[7] = {0};
    int kS[7] = {0}, sS[7] = {0};
    int seq[] = {5, 12, 6, 19, 13}; // homes mod 7: 5->5, 12->5(6), 6->6(0), 19->5(1), 13->6(2)
    for (int i = 0; i < 5; i++) {
        lpProbeInsert(kT, sT, 7, seq[i]);
        lpProbeInsert(kS, sS, 7, seq[i]);
    }
    showSlots("init: ", kS, sS, 7);

    lpRemoveTombstone(kT, sT, 7, 5);
    lpRemoveShift(kS, sS, 7, 5);
    showSlots("tomb: ", kT, sT, 7);
    showSlots("shft: ", kS, sS, 7);

    printf("shift search(12)=%d search(6)=%d search(19)=%d search(13)=%d\n",
           lpProbeSearch(kS, sS, 7, 12),
           lpProbeSearch(kS, sS, 7, 6),
           lpProbeSearch(kS, sS, 7, 19),
           lpProbeSearch(kS, sS, 7, 13));
    return 0;
}
