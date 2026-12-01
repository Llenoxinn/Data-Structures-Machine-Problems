// libs:
int main() {
    int items[10] = {0, 1, 2, 10, 4, 5, 20, 15, 33, 30};
    int size = 9;

    for (int step = 1; step <= 4; step++) {
        int minVal = items[1];
        int x = items[size];
        items[size] = minVal; // swap-to-tail style (shows sorted tail!)
        size--;
        int cur = 1;
        while (cur * 2 <= size) {
            int s = cur * 2;
            if (s + 1 <= size && items[s + 1] < items[s]) s++;
            if (items[s] < x) {
                items[cur] = items[s];
                cur = s;
            } else {
                break;
            }
        }
        items[cur] = x;
        printf("ext %d (min=%d) active[1..%d] | tail[%d..9]: ",
               step, minVal, size, size + 1);
        for (int i = 1; i <= size; i++) printf("%d ", items[i]);
        printf("| ");
        for (int i = size + 1; i <= 9; i++) printf("%d ", items[i]);
        printf("\n");
    }
    return 0;
}
