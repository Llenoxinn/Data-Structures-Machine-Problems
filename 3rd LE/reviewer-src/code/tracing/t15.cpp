// libs:
int main() {
    int items[20] = {0};
    int size = 0;
    int totalShifts = 0;
    int seq[] = {15, 30, 5, 2, 4, 20, 10, 33, 1};

    for (int k = 0; k < 9; k++) {
        int x = seq[k];
        items[++size] = x;
        int cur = size;
        int shifts = 0;
        while (cur / 2 > 0 && x < items[cur / 2]) {
            items[cur] = items[cur / 2];
            cur /= 2;
            shifts++;
        }
        items[cur] = x;
        totalShifts += shifts;
        printf("ins %2d (shifts=%d): ", x, shifts);
        for (int i = 1; i <= size; i++) printf("%d ", items[i]);
        printf("\n");
    }
    printf("total hole shifts = %d\n", totalShifts);
    return 0;
}
