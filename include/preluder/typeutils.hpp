#pragma once
#include "detail/config.hpp"
namespace prelude::typeutils
{


// whether T and U are the same types
template<class T, class U>
inline constexpr bool is_same = false;
template<class T> inline constexpr bool is_same<T, T> = true;

// whether T and U... have at least one common type
template<class T, class... U>
inline constexpr bool is_any_same = (is_same<T, U> || ...);

// whether T and U... are all the same types
template<class T, class... U>
inline constexpr bool is_all_same = (is_same<T, U> && ...);



namespace internal::typeutils {
    template<class T> struct [[nodiscard]] IsClassT {
        constexpr static bool VALUE = __is_class(T);
    };

    template<class T> struct [[nodiscard]] IsEnumT {
        constexpr static bool VALUE = __is_enum(T);
    };

    template<class T> struct [[nodiscard]] IsEnumClassT {
        constexpr static bool VALUE = __is_scoped_enum(T);
    };

    template<class T> struct [[nodiscard]] IsUnionT {
        constexpr static bool VALUE = __is_union(T);
    };


    template<class T, class... CtorArgs> struct [[nodiscard]] IsTrivConstructible {
        constexpr static bool VALUE = __is_trivially_constructible(T, CtorArgs...);
    };

    template<class T> struct [[nodiscard]] IsTrivDestructible {
        constexpr static bool VALUE = __is_trivially_destructible(T);
    };

    template<class T> struct [[nodiscard]] IsTrivCopyable {
        constexpr static bool VALUE = __is_trivially_copyable(T);
    };

    template<class T, class U> struct [[nodiscard]] IsTrivAssignable {
        constexpr static bool VALUE = __is_trivially_assignable(T, U);
    };


    template<class T> struct [[nodiscard]] IsLvRefT { constexpr static bool VALUE = false; };
    template<class T> struct [[nodiscard]] IsLvRefT<T&> { constexpr static bool VALUE = true; };
    template<class T> struct [[nodiscard]] IsLvRefT<T&&> { constexpr static bool VALUE = false; };

    template<class T> struct [[nodiscard]] IsRvRefT { constexpr static bool VALUE = false; };
    template<class T> struct [[nodiscard]] IsRvRefT<T&> { constexpr static bool VALUE = false; };
    template<class T> struct [[nodiscard]] IsRvRefT<T&&> { constexpr static bool VALUE = true; };


    template<class T> struct [[nodiscard]] RmLvRefT { using Type = T; };
    template<class T> struct [[nodiscard]] RmLvRefT<T&> { using Type = T; };

    template<class T> struct [[nodiscard]] RmRvRefT { using Type = T; };
    template<class T> struct [[nodiscard]] RmRvRefT<T&&> { using Type = T; };

    template<class T> struct [[nodiscard]] RmAllRefT { using Type = T; };
    template<class T> struct [[nodiscard]] RmAllRefT<T&> { using Type = T; };
    template<class T> struct [[nodiscard]] RmAllRefT<T&&> { using Type = T; };

    template<class T> struct [[nodiscard]] RmConstT { using Type = T; };
    template<class T> struct [[nodiscard]] RmConstT<const T> { using Type = T; };

    template<class T> struct [[nodiscard]] RmVolatileT { using Type = T; };
    template<class T> struct [[nodiscard]] RmVolatileT<volatile T> { using Type = T; };

    template<class T> struct [[nodiscard]] TypeWrapperT { using Type = T; };
    template<class T> struct [[nodiscard]] EnumUnderlyingT { using Type = __underlying_type(T); };
}


// remove lvalue reference(&) from T
template<class T> using RmLvRef = internal::typeutils::RmLvRefT<T>::Type;

// remove rvalue reference(&&) from T
template<class T> using RmRvRef = internal::typeutils::RmRvRefT<T>::Type;

// remove both lvalue and rvalue reference from T
template<class T> using RmAllRef = internal::typeutils::RmAllRefT<T>::Type;

// remove both const from T
template<class T> using RmConst = internal::typeutils::RmConstT<T>::Type;

// remove both volatile from T
template<class T> using RmVolatile = internal::typeutils::RmVolatileT<T>::Type;

// remove all qualifiers(lvalue/rvalue reference, const and volatile) from T
template<class T> using RmQuals = RmVolatile<RmConst<RmAllRef<T>>>;

// wrap a type inside a class, useful for making template parameters explicit-only
template<class T> using WrapType = internal::typeutils::TypeWrapperT<T>::Type;

// get underlying type of an enum
template<class T> using EnumBaseT = internal::typeutils::EnumUnderlyingT<T>::Type;



// whether T is a class
template<class T> constexpr bool is_class = internal::typeutils::IsClassT<T>::VALUE;

// whether T is an enum
template<class T> constexpr bool is_enum = internal::typeutils::IsEnumT<T>::VALUE;

// whether T is an enum class
template<class T> constexpr bool is_enum_class = internal::typeutils::IsEnumClassT<T>::VALUE;

// whether T is an enum class
template<class T> constexpr bool is_union = internal::typeutils::IsUnionT<T>::VALUE;


// whether T is trivially constructible
template<class T, class... Args> constexpr inline bool is_triv_constructible = 
    internal::typeutils::IsTrivConstructible<T>::VALUE
;
// whether T is trivially destructible
template<class T> constexpr inline bool is_triv_destructible = 
    internal::typeutils::IsTrivDestructible<T>::VALUE
;
// whether T is trivially copyable
template<class T> constexpr inline bool is_triv_copyable = 
    internal::typeutils::IsTrivCopyable<T>::VALUE
;
// whether T is trivially assignable to U
template<class T, class U> constexpr inline bool is_triv_assignable = 
    internal::typeutils::IsTrivAssignable<T, U>::VALUE
;


// whether T is an lvalue reference
template<class T> constexpr inline bool is_lv_ref = internal::typeutils::IsLvRefT<T>::VALUE;

// whether T is an lvalue reference
template<class T> constexpr inline bool is_rv_ref = internal::typeutils::IsRvRefT<T>::VALUE;

// whether T is an lvalue reference
template<class T> constexpr inline bool is_any_ref = is_lv_ref<T> || is_rv_ref<T>;



// get integral value of an enumerator (being compile-time is not guaranteed, see: enumerValCX)
constexpr inline auto enumerVal(auto enumerator) noexcept -> EnumBaseT<decltype(enumerator)> {
    return static_cast<EnumBaseT<decltype(enumerator)>>(enumerator);
}

// get integral value of an enumerator, guaranteed to be compile time
consteval inline auto enumerValCX(auto enumerator) noexcept -> EnumBaseT<decltype(enumerator)> {
    return static_cast<EnumBaseT<decltype(enumerator)>>(enumerator);
}



// cast an enumerator to another enum type (being compile-time is not guaranteed, see: enumCastCX)
template<class ToEnumT>
requires is_enum<ToEnumT> && is_enum<ToEnumT>
constexpr ToEnumT enumerConv(auto enumerator) noexcept {
    return static_cast<ToEnumT>(enumerVal(enumerator));
}

// cast an enumerator to another enum type, guaranteed to be compile time
template<class ToEnumT>
requires is_enum<ToEnumT> && is_enum<ToEnumT>
consteval ToEnumT enumerConvCX(auto enumerator) noexcept {
    return static_cast<ToEnumT>(enumerVal(enumerator));
}




}
