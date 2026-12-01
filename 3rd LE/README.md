# Third Long Exam (3rd LE) Reviewer — Trees, Heaps, and Hashing

Comprehensive study guide, compiled LaTeX textbook, verified C++17 codebase, and automated test suite covering **Binary Trees, Expression Trees, Binary Search Trees (BST), AVL Trees, Splay Trees, Binary Heaps, Heapsort, and Hash Tables** for **CMSC 123 (Data Structures)**.

## Contents

- **[Third Long Exam - Trees, Heaps, Hashing.pdf](Third%20Long%20Exam%20-%20Trees,%20Heaps,%20Hashing.pdf)** — Full 162-page compiled volume with complete lecture notes, 45 concept questions, 25 twisted tracing programs (`t01`–`t25`), 42 coding problems (`p01`–`p42`) split across Part 1 (Implementation) and Part 2 (Black-Box ADT Applications), real captured outputs, complexity tables, and pitfalls.
- **[Third Long Exam - Notes and Practice.pdf](Third%20Long%20Exam%20-%20Notes%20and%20Practice.pdf)** — Condensed 11-page cram sheet, unified 100-point mock exam, and answer key.
- **[`study-guides/`](study-guides/)** — GitHub-readable Markdown quick summaries, Part 2C complexity showdown templates, and the unified 100-point mock exam:
  - [`01-SUMMARY-trees-and-traversals.md`](study-guides/01-SUMMARY-trees-and-traversals.md)
  - [`02-SUMMARY-bst-avl-splay.md`](study-guides/02-SUMMARY-bst-avl-splay.md)
  - [`03-SUMMARY-heaps-and-heapsort.md`](study-guides/03-SUMMARY-heaps-and-heapsort.md)
  - [`04-SUMMARY-hashing-and-collision.md`](study-guides/04-SUMMARY-hashing-and-collision.md)
  - [`05-COMPLEXITY-SHOWDOWN.md`](study-guides/05-COMPLEXITY-SHOWDOWN.md)
  - [`06-MOCK-EXAM-3rd-LE.md`](study-guides/06-MOCK-EXAM-3rd-LE.md) & [`07-MOCK-EXAM-3rd-LE-SOLUTIONS.md`](study-guides/07-MOCK-EXAM-3rd-LE-SOLUTIONS.md)
- **[`cheatsheets/`](cheatsheets/)** — 8 focused one-page rapid-review sheets covering every exam rule and edge case (`01-binary-trees-cheatsheet.md` through `08-exam-day-checklist.md`).
- **[`flashcards/`](flashcards/)** — 6 collapsible active-recall Q&A decks (60 total cards across Trees, BST, AVL/Splay, Heaps, Hashing, and Complexity Traps).
- **[`drills/`](drills/README.md)** — 10 standalone verified C++17 drills (`01-tree-traversals-iter.cpp` through `10-hash-bloom-filter.cpp`: Morris traversal, BST LCA/distance, $d$-ary heap, Huffman cost, Robin Hood hashing, Cuckoo hashing, Bloom filter).
- **[`reviewer-src/`](reviewer-src/README.md)** — Modular LaTeX source (`src/`), ADT libraries (`code/lib/`), lecture listings (`code/listings/`), live demos (`code/notes/`), tracing programs (`t01`–`t25`), solutions (`p01`–`p42`), captured outputs (`code/out/`), and randomized + leak-checked test suites (`code/test/`).

## Directory Layout

```text
3rd LE/
├── Third Long Exam - Trees, Heaps, Hashing.pdf
├── Third Long Exam - Notes and Practice.pdf
├── README.md
├── study-guides/
│   ├── 01-SUMMARY-trees-and-traversals.md
│   ├── 02-SUMMARY-bst-avl-splay.md
│   ├── 03-SUMMARY-heaps-and-heapsort.md
│   ├── 04-SUMMARY-hashing-and-collision.md
│   ├── 05-COMPLEXITY-SHOWDOWN.md
│   ├── 06-MOCK-EXAM-3rd-LE.md
│   └── 07-MOCK-EXAM-3rd-LE-SOLUTIONS.md
└── reviewer-src/
    ├── README.md
    ├── code/
    │   ├── build.sh
    │   ├── lib/         # bintree.h, bst.h, avl.h, splay.h, heap.h, hashtable.h, harness.h, testutil.h
    │   ├── listings/    # Part I lecture listings (6 files)
    │   ├── notes/       # Live lecture demos (6 files)
    │   ├── tracing/     # Section B tracing programs (t01..t25)
    │   ├── sol/         # Section C worked solutions (p01..p42)
    │   ├── test/        # Self-checking & COUNT_BLOCKS leak suites (7 files)
    │   └── out/         # Verbatim stdout captured from every demo & trace (31 files)
    └── src/             # Modular LaTeX book & condensed cram-sheet source
```

## Building & Testing

Run all 6 lecture demos, 25 tracing programs, and 7 automated C++17 test suites (with `-Wall -Wextra` and heap-allocation leak checks):

```bash
bash reviewer-src/code/build.sh
```

On Windows PowerShell (using Git Bash + MSYS2 MinGW `g++`):

```powershell
$env:PATH = "C:\msys64\mingw64\bin;" + $env:PATH
& "C:\Program Files\Git\bin\bash.exe" "3rd LE/reviewer-src/code/build.sh"
```

## Connections to Coursework MPs & Companion Repositories

| Module / Repo | Coverage | Direct Links in `3rd LE/` |
| :--- | :--- | :--- |
| [**MP 10: Expression Trees**](../MP%2010/README.md) | Rightmost-operator left-associative parser & evaluator | `listings/bintree_ops.cpp`, `tracing/t03.cpp`, `sol/p06.cpp` |
| [**MP 11: Parent-Linked BST**](../MP%2011/README.md) | `ancestor`, `descendant`, `successor`, `predecessor` | `lib/bst.h`, `tracing/t08.cpp`, `sol/p10.cpp` |
| [**MP 12: Self-Balancing AVL Tree**](../MP%2012/README.md) | Rotations, balance factor, probe-counted `search` | `lib/avl.h`, `tracing/t10.cpp`–`t13.cpp`, `sol/p16.cpp`–`p18.cpp` |
| [**MP 13: Min-Heap Validator**](../MP%2013/README.md) | 0-indexed array heap invariant check | `listings/heap_ops.cpp`, `tracing/t18.cpp`, `sol/p22.cpp` |
| [**Leaf-it-to-Me**](https://github.com/Llenoxinn/Leaf-it-to-Me) | Trees, Traversals, BST, AVL, Splay & 22-problem playbook | `ch01-trees.tex`–`ch04-splay.tex`, `sol/p01.cpp`–`p21.cpp` |
| [**Heap-Heap-Hooray**](https://github.com/Llenoxinn/Heap-Heap-Hooray) | 1-indexed Min/Max-Heaps, Floyd build, Heapsort & DualHeap | `ch05-heaps.tex`, `sol/p22.cpp`–`p28.cpp`, `sol/p37.cpp`–`p41.cpp` |
| [**HashbyHash**](https://github.com/Llenoxinn/HashbyHash) | Linear/Quadratic/Double probing, shift-delete, BST-chaining (`hash.cpp`) & zero-alloc rehash | `ch06-hashing.tex`, `sol/p29.cpp`–`p36.cpp`, `sol/p42.cpp` |
