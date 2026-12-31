#pragma once
// Test checks that stay in every build type. (assert() disappears under -DNDEBUG, which is
// how a Release build once passed tests that were failing.)
#include <cstdio>
#include <cstdlib>
#define CHECK(cond)                                                                     \
    do {                                                                                \
        if (!(cond)) {                                                                  \
            std::fprintf(stderr, "[FAIL] %s:%d: %s\n", __FILE__, __LINE__, #cond);      \
            std::exit(1);                                                               \
        }                                                                               \
    } while (0)
