/* Force-included (g++ -include) before every program of the 3rd LE book.
   Listings themselves start at their first type or function. */
#ifndef THIRD_LE_HARNESS_H
#define THIRD_LE_HARNESS_H

#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <new>
#include <queue>
#include <stack>
#include <string>

using namespace std;

#ifdef COUNT_BLOCKS
/* Test builds only: count live heap allocations to detect memory leaks. */
long g_live_blocks = 0;

void *operator new(size_t n) {
    void *p = std::malloc(n ? n : 1);
    if (!p) throw std::bad_alloc();
    g_live_blocks++;
    return p;
}

void *operator new[](size_t n) {
    void *p = std::malloc(n ? n : 1);
    if (!p) throw std::bad_alloc();
    g_live_blocks++;
    return p;
}

void operator delete(void *p) noexcept {
    if (p) {
        g_live_blocks--;
        std::free(p);
    }
}

void operator delete(void *p, size_t) noexcept {
    if (p) {
        g_live_blocks--;
        std::free(p);
    }
}

void operator delete[](void *p) noexcept {
    if (p) {
        g_live_blocks--;
        std::free(p);
    }
}

void operator delete[](void *p, size_t) noexcept {
    if (p) {
        g_live_blocks--;
        std::free(p);
    }
}
#endif

int g_fail = 0;
int g_checks = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        g_checks++;                                                          \
        if (!(cond)) {                                                       \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);           \
            g_fail++;                                                        \
        }                                                                    \
    } while (0)

#define DONE()                                                               \
    do {                                                                     \
        printf("%s: %d checks, %d failures\n", g_fail ? "FAILED" : "ok",     \
               g_checks, g_fail);                                            \
        return g_fail != 0;                                                  \
    } while (0)

#endif
