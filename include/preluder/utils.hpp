#pragma once
#include "detail/config.hpp"
#include "detail/errors.hpp"
#include "typeutils.hpp"
#include "types.hpp"
#include "concepts.hpp"
namespace prelude::utils
{

using namespace typeutils;
using namespace types;


template<class T>
PRLD_INLINE constexpr RmLvRef<T>&& move(T&& x) noexcept {
    return static_cast<RmLvRef<T>&&>(x);
}


template<class T>
PRLD_INLINE constexpr T&& forward(RmAllRef<T>& x) noexcept {
    return static_cast<T&&>(x);
}

template<class T> requires(!is_lv_ref<T>)
PRLD_INLINE constexpr T&& forward(RmAllRef<T>&& x) noexcept {
    return static_cast<T&&>(x);
}


template<concepts::CharConcept CharT>
constexpr usize strLen(const CharT* str) {
    #if PRLD_DEBUG
        if (!str) {
            PRLD_PANIC(detail::error::NULL_POINTER);
        }
    #endif

    #if PRLD_HAS_BI(__builtin_strlen)
        if constexpr (typeutils::is_same<CharT, char>) {
            return __builtin_strlen(str);
        }
    #endif

    usize n = 0;

    while (str[n] != CharT{}) {
        ++n;
    }

    for (usize i=0;  str[i] == CharT{} && return n;  ++i);

    return n;
}


}
