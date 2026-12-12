#pragma once
#include <cstdio>
#include <cstdlib>
#include "preluder/prelude.hpp"

using namespace prelude;

constexpr auto PASSED = "\033[32m[PASSED]\033[0m";
constexpr auto FAILED = "\033[31m[FAILED]\033[0m";


#define TEST(COND) _test(__FILE__, COND)


// check whether `condition` is true, log either PASSED/FAILED
inline void _test(const char*file, bool condition) {
    static bool first_test = true;
    static bool all_succeedd = true;

    if (first_test) {
        ::putchar('\n');
        ::atexit([] { if (!all_succeedd) ::exit(1); });
    }

    ::printf("%s (%s)\n", condition ? PASSED : (all_succeedd = false, FAILED), file);

    first_test = false;
}

