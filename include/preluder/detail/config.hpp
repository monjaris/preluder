#pragma once
#include "errors.hpp"

#if __cplusplus < 201703
    #error "preluder requires at least C++17"
#endif

#if defined _MSVC_VER
    #error "MSVC is not supported, use clang, gcc or intel c++ compilers"
#endif


#define PRLD_HAS_BI(BUILTIN) __has_builtin(BUILTIN)
#define PRLD_INLINE [[gnu::always_inline]] inline


#if defined NDEBUG || defined PRLD_RELEASE
    #define PRLD_DEBUG (false)
#else
    #define PRLD_DEBUG (true)
#endif


#define PRLD_PANIC(MSG) \
    __builtin_printf("(PRLD_PANIC!) %s.\n", MSG); \
    __builtin_abort()
