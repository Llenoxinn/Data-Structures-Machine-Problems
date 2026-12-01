# 3rd LE Reviewer: Trees, Heaps, and Hashing

Source of `../Third Long Exam - Trees, Heaps, Hashing.pdf` and `../Third Long Exam - Notes and Practice.pdf`.

```text
code/        every program shown in the book
  lib/       course data structures (bintree.h, bst.h, avl.h, splay.h, heap.h, hashtable.h) + test harness
  listings/  Part I listings (bintree_ops.cpp, bst_ops.cpp, avl_ops.cpp, splay_ops.cpp, heap_ops.cpp, hash_ops.cpp)
  notes/     demo programs whose output is printed in Part I
  tracing/   Section B programs t01..t25
  sol/       Section C solutions p01..p42
  test/      self-checking tests (samples, brute force oracles, heap-block leak checks)
  out/       captured program output, included verbatim in the PDF
src/         LaTeX source (reviewer.tex and condensed.tex)
```

## Build

1. Programs and tests (`g++` in `PATH`, e.g., MSYS2 MinGW; on Windows run with Git Bash or MSYS2 Bash rather than WSL `bash`):

```bash
bash code/build.sh            # compile and run everything
bash code/build.sh t12        # only files whose name contains "t12"
```

On Windows PowerShell:

```powershell
& "C:\Program Files\Git\bin\bash.exe" -c 'export PATH="/c/msys64/mingw64/bin:$PATH"; bash code/build.sh'
```

Each test prints `ok: N checks, 0 failures`.

2. PDFs (MiKTeX `pdflatex`):

```bash
cd src
pdflatex -interaction=nonstopmode -halt-on-error -disable-installer reviewer.tex
pdflatex -interaction=nonstopmode -halt-on-error -disable-installer reviewer.tex
pdflatex -interaction=nonstopmode -halt-on-error -disable-installer condensed.tex
pdflatex -interaction=nonstopmode -halt-on-error -disable-installer condensed.tex
```

Run step 1 before step 2 whenever a program changes: the book includes `code/out/*.txt`.
