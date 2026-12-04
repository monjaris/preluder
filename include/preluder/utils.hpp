#pragma once
#include "detail/config.hpp"
#include "typeutils.hpp"
namespace prelude::utils
{

using namespace typeutils;


template<class T> PRLD_INLINE
constexpr RmLvRef<T>&& move(T&& x) {
    return static_cast<RmLvRef<T>&&>(x);
}


template<class T> PRLD_INLINE
constexpr T&& forward(RmAllRef<T>& x) noexcept {
    return static_cast<T&&>(x);
}

template<class T> PRLD_INLINE
constexpr T&& forward(RmAllRef<T>&& x) noexcept {
    static_assert(!is_lv_ref<T>, "Cannot forward an rvalue as an lvalue");
    return static_cast<T&&>(x);
}


}
