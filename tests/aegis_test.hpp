#pragma once
// A tiny test helper, so the project needs no outside test framework yet.
// AEGIS_CHECK records a failure but keeps going, so one run shows every
// broken check instead of stopping at the first one.

#include <cstdio>

namespace aegis::test {

inline int& failure_count() {
    static int count = 0;
    return count;
}

// Call at the end of main(): prints a summary and gives CTest its exit code.
inline int finish(const char* suite) {
    const int failures = failure_count();
    if (failures == 0) {
        std::printf("[PASS] %s\n", suite);
        return 0;
    }
    std::printf("[FAIL] %s: %d check(s) failed\n", suite, failures);
    return 1;
}

}  // namespace aegis::test

// A macro (not a function) so it can print the exact expression, file
// and line of the check that failed.
#define AEGIS_CHECK(expr)                                              \
    do {                                                               \
        if (!(expr)) {                                                 \
            std::printf("  check failed: %s (%s:%d)\n", #expr,         \
                        __FILE__, __LINE__);                           \
            ++::aegis::test::failure_count();                          \
        }                                                              \
    } while (0)
