// Part 2 Black-Box Hashing ADT applications (ChainingHashTable & HashMap only).
bool hasPairSum(int a[], int n, int target) {
    ChainingHashTable seen(211);
    for (int i = 0; i < n; i++) {
        int need = target - a[i];
        if (seen.search(need)) return true;
        seen.insert(a[i]);
    }
    return false;
}

int subarraySumEqualsK(int a[], int n, int k) {
    HashMap prefixCount;
    prefixCount.put(0, 1);
    int prefix = 0;
    int total = 0;
    for (int i = 0; i < n; i++) {
        prefix += a[i];
        int want = prefix - k;
        if (prefixCount.containsKey(want)) {
            total += prefixCount.get(want);
        }
        prefixCount.put(prefix, prefixCount.get(prefix) + 1);
    }
    return total;
}

bool isSubsetADT(int a[], int n, int b[], int m) {
    ChainingHashTable setB(211);
    for (int i = 0; i < m; i++) setB.insert(b[i]);
    for (int i = 0; i < n; i++) {
        if (!setB.search(a[i])) return false;
    }
    return true;
}

int countMissingInRange(int arr[], int n, int low, int high) {
    if (low > high) return 0;
    ChainingHashTable present(211);
    for (int i = 0; i < n; i++) present.insert(arr[i]);
    int missing = 0;
    for (int v = low; v <= high; v++) {
        if (!present.search(v)) missing++;
    }
    return missing;
}
