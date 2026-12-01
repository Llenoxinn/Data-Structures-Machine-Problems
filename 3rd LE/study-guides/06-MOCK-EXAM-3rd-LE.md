# CMSC 123 — Unified Third Long Exam (Mock Exam, 100 Points)

- **Coverage:** Trees & Expression Trees (MP 10), Parent-Linked BSTs (MP 11), AVL & Splay Trees (MP 12), Binary Heaps & Heapsort (MP 13), and Hash Tables (`HashbyHash`).
- **Recommended Time:** 90–120 minutes (closed notes).
- **Answer Key:** [`07-MOCK-EXAM-3rd-LE-SOLUTIONS.md`](07-MOCK-EXAM-3rd-LE-SOLUTIONS.md)

---

## Part 1: Implementation Under Twists & Constraints (50 Points)

### 1A. Single-Pass Unique BST Insert & $O(1)$-Space Destructor (15 points)
Assume parent-linked `struct BSTNode { int item; BSTNode *left, *right, *parent; };` with `BSTNode *root; int size;`.
1. **(10 pts)** Implement `bool NoDupBST::insertUnique(int x)` inserting strictly unique keys without calling `search()` or any helper function, in $O(h)$ time and $O(1)$ space.
2. **(5 pts)** Implement `NoDupBST::~NoDupBST()` in $\Theta(n)$ time and strictly $O(1)$ auxiliary space without calling `remove()`, using recursion, or allocating a stack/queue.

### 1B. AVL Rotations & 4-Case Rebalancing (10 points)
Given `struct AVLNode { int item, height; AVLNode *left, *right, *parent; };` with `h(leaf) = 0` and `h(NULL) = -1`, implement `rightRotate(y)`, `leftRotate(x)`, and `rebalance(u)` fixing LL, LR, RR, and RL imbalances in $O(1)$ time. Update node heights in the exact dependency order and maintain `parent` links consistently.

### 1C. Arbitrary-Index `deleteAt(int idx)` on a 1-Indexed Min-Heap (10 points)
Implement `bool FlexibleMinHeap::deleteAt(int idx)` ($1 \le \text{idx} \le \text{size}$) in $O(\log n)$ time and $O(1)$ space (iterative only).
- **Ban:** You are **NOT allowed** to call `remove()`, `extractMin()`, or `decreaseKey()`.
- **Trap:** Handle replacements `items[size]` that must percolate **UP** as well as those that percolate **DOWN**.

### 1D. Zero-Allocation Pointer-Transfer `rehash()` (15 points)
For a dynamic Separate Chaining hash table storing `ChainNode **table`, `int cap`, `int size` (with `hashMod(x, cap)` handling negative integers cleanly), implement `void DynamicChainTable::rehash()` expanding capacity to `nextPrime(2 * cap)`:
- **Ban:** You are **NOT allowed** to call `insert()`, and you must **NOT call `new ChainNode` or `delete ChainNode`** — re-link every existing `ChainNode*` directly into the new bucket array and free only `oldTable`.

---

## Part 2: Black-Box ADT Applications & Complexity Showdown (50 Points)

Treat every ADT below as a strict black box. Touching `root`, `items[]`, `table[]`, or internal node pointers forfeits credit.

| `BST` (Unique Keys) | `MinHeap` / `MaxHeap` | `HashMap` | `Queue` |
| :--- | :--- | :--- | :--- |
| `insert(x)`, `remove(x)` | `insert(x)` | `put(k, v)`, `remove(k)` | `push(x)`, `pop()` |
| `search(x)` -> `bool` | `getMin()` / `getMax()` | `get(k)`, `containsKey(k)` | `front()` |
| `minimum()`, `maximum()` | `extractMin()` / `extractMax()` | `getSize()`, `isEmpty()` | `size()`, `empty()` |
| `getSize()`, `isEmpty()` | `getSize()`, `isEmpty()` | | |

### 2A. Non-Destructive Range Extract (15 points)
Implement `int rangeExtract(BST &t, int lo, int hi, int out[])` writing all keys $x \in [lo, hi]$ from `t` into `out[]` in strictly ascending order and returning the count written. When the function returns, `t` must still contain its exact original elements.

### 2B. Running Median Stream (10 points)
Implement class `StreamMedian` using one `MaxHeap` and one `MinHeap` (public ADT methods only) supporting `addNumber(int x)` in $O(\log n)$ time and `double getMedian()` in $O(1)$ time.

### 2C. Capitol Broadcast First-Unique Stream (15 points)
Implement `string firstUniqueStream(string stream)` using only `HashMap` and `queue<char>` in $O(n)$ average time: after each arriving character, emit the earliest character seen so far with frequency $1$ (or `'#'` if none exists). Example: `"aabcbd"` $\to$ `"a#bbcc"`.

### 2D. Comparative Complexity Showdown (10 points)
Analyze your solution to **2A (`rangeExtract`)** if the ordered set used (a) an Unsorted Linked List, (b) a Sorted Array, (c) an Unbalanced BST, and (d) an AVL Tree. Then analyze **2C (`firstUniqueStream`)** if `HashMap` used (e) Linear Probing, (f) Linked-List Chaining, and (g) Unbalanced BST Chaining (`hash.cpp`). State call counts, average vs. worst-case per-call costs, and final Big-$O$ bounds in full.
