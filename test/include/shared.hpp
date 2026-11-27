#pragma once

#include <cstdio>
#include "preluder/prelude.hpp"

using namespace prelude;

constexpr auto PASSED = "\033[32m[PASSED]\033[0m";
constexpr auto FAILED = "\033[31m[FAILED]\033[0m";


void test(bool condition) {
    static bool first_test = true;
    if (first_test) {
        ::putchar('\n');
    }

    ::printf("%s\n", condition ? PASSED : FAILED);

    first_test = false;
}

