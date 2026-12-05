#pragma once
#include "types.hpp"
#include "typeutils.hpp"
#if __cplusplus >= 202002L
namespace prelude::concepts
{

namespace tu = typeutils;


// resolves when T and U are the same types
template<class T, class U> concept EqConcept = typeutils::is_same<T, U>;

// resolves when T and U are the same types (variadic)
template<class T, class... U>
concept AnyEqConcept = typeutils::is_any_same<T, U...>;

// resolves when T and U are the same types (variadic)
template<class T, class... U>
concept AllEqConcept = typeutils::is_all_same<T, U...>;



// resolves when T is an lvalue reference
template<class T>
concept LvRefConcept = tu::is_lv_ref<T>;

// resolves when T is an rvalue reference
template<class T>
concept RvRefConcept = tu::is_rv_ref<T>;

// resolves when T is an lvalue or rvalue reference
template<class T>
concept AnyRefConcept = tu::is_any_ref<T>;



// resolves when T is a character type
template<class T>
concept CharConcept = (
    typeutils::is_any_same<typeutils::RmQuals<T>,
        char, signed char, unsigned char, wchar_t,
        types::char8, types::char16, types::char32
    >
);


// resolves when T is a signed integer type
template<class T>
concept IntConcept = (
    typeutils::is_any_same<typeutils::RmQuals<T>,
        types::int8, types::int16, types::int32, types::int64
    >
);


// resolves when T is an unsigned integer type
template<class T>
concept UintConcept = (
    typeutils::is_any_same<typeutils::RmQuals<T>,
        types::uint8, types::uint16, types::uint32, types::uint64
    >
);


// resolves when T is a floating point type
template<class T>
concept FloatConcept = (
    typeutils::is_any_same<typeutils::RmQuals<T>,
        types::real32, types::real64
    >
);


// resolves when T is a number type
template<class T>
concept AnyIntConcept = (
    IntConcept<T> || UintConcept<T>
);


// resolves when T is a number type
template<class T>
concept NumericConcept = (
    IntConcept<T> || UintConcept<T> || FloatConcept<T>
);


}

#endif  // __cplusplus >= 202002L
