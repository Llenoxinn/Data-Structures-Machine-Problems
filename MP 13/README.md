# MP 13: Min-Heap Array Validator

## Overview

`minHeapCheck.cpp` verifies whether a 0-indexed integer array stored in a fixed-size buffer (`MAX = 20`) satisfies the binary min-heap order property.

## How It Works

Implemented in [minHeapCheck.cpp](minHeapCheck.cpp):

- **`#define MAX 20`** — Fixed upper bound on the array capacity.
- **`bool isHeap(int A[], int n)`** — Iterates over every internal node index `i` from `0` through `(n / 2) - 1`, computes its left (`2 * i + 1`) and right (`2 * i + 2`) child indices, and checks that `A[i] <= A[left]` and `A[i] <= A[right]` whenever each child is within bounds (`< n`). Returns `false` on the first violation, or `true` if all parent-child pairs hold.

## Input / Output Format

- **Input:** An integer `n` (`1 <= n <= 20`), followed by `n` space-separated integers representing the array elements in level order.
- **Output:** `Yes` if the array satisfies the min-heap invariant, or `No` otherwise.

## Build & Run

```bash
g++ -std=c++17 minHeapCheck.cpp -o mp13
./mp13
```

### Example

Input (valid min-heap):

```text
6
5 10 8 15 20 9
```

Output:

```text
Yes
```

Input (not a min-heap):

```text
6
5 14 8 11 20 9
```

Output:

```text
No
```

## Related 3rd LE Study Materials

- [3rd LE Chapter 5 — Binary Heaps & Heapsort](../3rd%20LE/reviewer-src/src/ch05-heaps.tex)
- [Binary Heaps Cheat Sheet](../3rd%20LE/cheatsheets/06-binary-heaps-cheatsheet.md) & [Heaps Flashcards](../3rd%20LE/flashcards/04-heaps-flashcards.md)
- [Heap Validator Solution (`sol/p22.cpp`)](../3rd%20LE/reviewer-src/code/sol/p22.cpp) & [MP 13 + UP-Percolate Trace (`tracing/t18.cpp`)](../3rd%20LE/reviewer-src/code/tracing/t18.cpp)
