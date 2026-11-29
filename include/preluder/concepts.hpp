#pragma once
#include "types.hpp"
#include "typeutils.hpp"

#if __cplusplus >= 202002L


namespace prelude::concepts
{


// check if T and U are same type
template<class T, class U> concept SamenessConcept = typeutils::is_same<T, U>;

// check if T and U are same type (variadic)
template<class T, class... U>
concept AnySamenessConcept = typeutils::is_any_same<T, U...>;


template<class T> struct IsRef { constexpr static bool value = false; };
template<class T> struct IsRef<T&> { constexpr static bool value = true; };
template<class T> struct IsRef<T&&> { constexpr static bool value = false; };
//
template<class T> struct IsRvRef { constexpr static bool value = false; };
template<class T> struct IsRvRef<T&> { constexpr static bool value = false; };
template<class T> struct IsRvRef<T&&> { constexpr static bool value = true; };
//
template<class T> struct IsConst { constexpr static bool value = false; };
template<class T> struct IsConst<T&> { constexpr static bool value = false; };
template<class T> struct IsConst<T&&> { constexpr static bool value = true; };


template<class T> struct RemoveReference { using Type = T; };
template<class T> struct RemoveReference<T&> { using Type = T; };
template<class T> struct RemoveReference<T&&> { using Type = T; };
//
template<class T> struct RemoveRvReference { using Type = T; };
template<class T> struct RemoveRvReference<T&&> { using Type = T; };
//
template<class T> struct RemoveConstImpl { using Type = T; };
template<class T> struct RemoveConstImpl<const T> { using Type = T; };


// Remove reference from T
template<class T> using UnRef = RemoveReference<T>::Type;
// Remove rvalue reference from T
template<class T> using UnRvRef = RemoveRvReference<T>::Type;
// Remove const from T
template<class T> using UnConst = RemoveConstImpl<T>::Type;
// Remove const and reference from T
template<class T> using UnRefConst = RemoveConstImpl<RemoveReference<T>>::Type;


template<class T> struct UnDeduceImpl { using Type = T; };
template<class T> using UnDeduce = UnDeduceImpl<T>::Type;


template<class CharT>
concept CharConcept = (
    typeutils::is_any_same<CharT,
        types::char8, types::uchar8, types::char16, types::char32
    >
);

template<class IntT>
concept IntConcept = (
    typeutils::is_any_same<IntT,
        types::int8, types::int16, types::int32, types::int64
    >
);

template<class UintT>
concept UintConcept = (
    typeutils::is_any_same<UintT, types::uint8, types::uint16, types::uint32, types::uint64>
);

template<class FloatT>
concept FloatConcept = (
    typeutils::is_any_same<FloatT, types::real32, types::real64>
);

}


#endif  // __cplusplus >= 202002L
