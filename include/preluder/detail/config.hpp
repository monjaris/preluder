#pragma once

#if __cplusplus < 201703
    #error "preluder requires at least C++17"
#endif

#if defined _MSVC_VER
    #error "MSVC is not supported, use clang, gcc or intel c++ compilers"
#endif


#define PRLD_HAS_BI(BUILTIN) __has_builtin(BUILTIN)


#define PRLD_INLINE [[gnu::always_inline]] inline
