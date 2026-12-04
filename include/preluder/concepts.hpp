#pragma once
#include "types.hpp"
#include "typeutils.hpp"
#if __cplusplus >= 202002L
namespace prelude::concepts
{


// check if T and U are same type
template<class T, class U> concept EqConcept = typeutils::is_same<T, U>;

// check if T and U are same type (variadic)
template<class T, class... U>
concept AnyEqConcept = typeutils::is_any_same<T, U...>;


template<typename CharT>
concept CharConcept = (
    typeutils::is_any_same<typeutils::RmQuals<CharT>,
        char, unsigned char, wchar_t,
        types::ichar8, types::char16, types::char32
    >
);


template<typename IntT>
concept IntConcept = (
    typeutils::is_any_same<typeutils::RmQuals<IntT>,
        types::int8, types::int16, types::int32, types::int64
    >
);


template<typename UintT>
concept UintConcept = (
    typeutils::is_any_same<typeutils::RmQuals<UintT>,
        types::uint8, types::uint16, types::uint32, types::uint64
    >
);


template<typename FloatT>
concept FloatConcept = (
    typeutils::is_any_same<typeutils::RmQuals<FloatT>,
        types::real32, types::real64
    >
);


template<typename NumericT>
concept NumericConcept = (
    IntConcept<NumericT> || UintConcept<NumericT> || FloatConcept<NumericT>
);


}

#endif  // __cplusplus >= 202002L
