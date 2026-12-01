# CMSC 123 — Third Long Exam Mock Solutions & Rubric

Every solution below corresponds directly to compiled, verified, leak-checked C++17 code in [`3rd LE/reviewer-src/code/sol/`](../reviewer-src/code/sol/).

---

## Part 1 Solutions (50 Points)

### 1A. `NoDupBST::insertUnique` & `~NoDupBST()` (15 pts) — [`sol/p08.cpp`](../reviewer-src/code/sol/p08.cpp)
- **`insertUnique` (10 pts):**
  - If `root == NULL`, allocate root and set `size = 1` (2 pts).
  - Single downward search loop tracking `prev = NULL`; if `x == cur->item` return `false` immediately with zero allocation (4 pts).
  - Attach new node to `prev->left` or `prev->right`, set `n->parent = prev`, increment `size` (4 pts).
- **`~NoDupBST()` (5 pts):**
  - Iterative post-order parent-pointer walk: clear `cur->left = NULL` before stepping left, else clear `cur->right = NULL` before stepping right; when both are `NULL`, save `p = cur->parent`, `delete cur`, and set `cur = p`. Set `root = NULL; size = 0;` ($\Theta(n)$ time, $O(1)$ space).

### 1B. AVL Rotations & Rebalancing (10 pts) — [`sol/p16.cpp`](../reviewer-src/code/sol/p16.cpp)
- Rewire child and `parent` links around `y`/`x` cleanly, handling moved subtree `B` (`if (b != NULL) b->parent = ...`) and `p`'s left/right child pointer (4 pts).
- Update the moved-down old subtree root's height **first**, then the promoted new root's height (2 pts).
- In `rebalance(u)`: update `u->height`; handle LL, LR (`leftRotate(u->left)` then `rightRotate(u)`), RR, and RL (`rightRotate(u->right)` then `leftRotate(u)`) in $O(1)$ time (4 pts).

### 1C. `FlexibleMinHeap::deleteAt(int idx)` (10 pts) — [`sol/p24.cpp`](../reviewer-src/code/sol/p24.cpp)
- Guard `idx < 1 || idx > size` (1 pt); overwrite `items[idx] = items[size--]` (2 pts).
- If `idx <= size`, compare `idx > 1 && items[idx] < items[idx / 2]`: sift **UP** when smaller than parent (4 pts), else sift **DOWN** iteratively guarding `s + 1 <= size` (3 pts).

### 1D. Zero-Alloc Pointer-Transfer `DynamicChainTable::rehash()` (15 pts) — [`sol/p32.cpp`](../reviewer-src/code/sol/p32.cpp)
- Allocate `newTable = new ChainNode*[newCap]` initialized to `NULL` with `newCap = nextPrime(2 * oldCap)` (3 pts).
- For every old bucket `i`, save `nxt = cur->next` before relinking, compute negative-safe `b = hashMod(cur->data, newCap)`, push existing `cur` onto `newTable[b]` (8 pts).
- Free only `delete[] oldTable`, update `table = newTable; cap = newCap;` (4 pts). Zero `ChainNode` allocations/frees!

---

## Part 2 Solutions (50 Points)

### 2A. `rangeExtract(BST &t, int lo, int hi, int out[])` (15 pts) — [`sol/p13.cpp`](../reviewer-src/code/sol/p13.cpp)
- Loop while `!t.isEmpty()`: `mn = t.minimum(); t.remove(mn); restore.push(mn);` (6 pts).
- If `lo <= mn && mn <= hi`, append `mn` to `out[]` (3 pts).
- Drain `restore` back into `t` with `t.insert(...)` so `t` retains every original key (6 pts).

### 2B. `StreamMedian` (10 pts) — [`sol/p28.cpp`](../reviewer-src/code/sol/p28.cpp)
- Push `x` into `MaxHeap lower` if empty or `x <= lower.getMax()`, else into `MinHeap upper` (4 pts).
- Rebalance sizes so `lower.getSize()` is either `upper.getSize()` or `upper.getSize() + 1` (4 pts).
- Return `lower.getMax()` when odd, average of `lower.getMax()` and `upper.getMin()` when even (2 pts).

### 2C. `firstUniqueStream(string stream)` (15 pts) — [`sol/p34.cpp`](../reviewer-src/code/sol/p34.cpp)
- For each char `c`: increment count in `HashMap`; push `c` onto `queue<char>` only when `count == 1` (5 pts).
- `while (!q.empty() && freq.get(q.front()) > 1) q.pop();` (6 pts — each char pushed/popped at most once, $\Theta(n)$ amortized queue work!).
- Append `q.empty() ? '#' : q.front()` to result string (4 pts).

### 2D. Complexity Showdown (10 pts) — Full Guide: [`05-COMPLEXITY-SHOWDOWN.md`](05-COMPLEXITY-SHOWDOWN.md)
- **`rangeExtract`** makes $n$ calls each to `minimum()`, `remove()`, and `insert()`:
  - Unsorted List: $n \times O(n) = \mathbf{O(n^2)}$.
  - Sorted Array: `minimum()` is $O(1)$ at index $0$, **but** removing front shifts $n$ elements and inserting arbitrary keys shifts $O(n)$ $\implies \mathbf{O(n^2)}$.
  - Unbalanced BST: Avg $n \times O(\log n) = \mathbf{O(n \log n)}$; Worst (sorted keys skew tree to $h = n - 1$) $\implies \mathbf{O(n^2)}$.
  - AVL Tree: $O(\log n)$ worst-case per operation $\implies \mathbf{O(n \log n)}$ **worst-case**.
- **`firstUniqueStream`** performs $\le 2n$ queue operations ($O(n)$ total) and $\Theta(n)$ `HashMap` lookups/updates:
  - Linear Probing: Avg $\mathbf{O(n)}$; Worst (full table / primary clustering) $\mathbf{O(n^2)}$.
  - LL Chaining: Avg $\mathbf{O(n)}$; Worst (all keys collide into 1 bucket) $\mathbf{O(n^2)}$.
  - BST Chaining (`hash.cpp`): Avg $\mathbf{O(n)}$; Worst (all keys collide in sorted order) $\mathbf{O(n^2)}$ (improves to $\mathbf{O(n \log n)}$ if buckets are AVL trees).
