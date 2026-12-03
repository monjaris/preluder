#pragma once
#include "detail/config.hpp"
namespace prelude::types {


#if defined PRLD_STATIC_CAST_MACRO
    #define CAST static_cast
#endif

#if !defined PRLD_NO_NULLPTR_ALIAS
    using nullptr_t = decltype(nullptr);
#endif


using usize  = decltype(sizeof(0));
using isize  = decltype(static_cast<char*>(nullptr) - static_cast<char*>(nullptr));

using ichar8 = signed char;
using uchar8 = unsigned char;
using char16 = char16_t;
using char32 = char32_t;

using int8 = __INT8_TYPE__;
using int16 = __INT16_TYPE__;
using int32 = __INT32_TYPE__;
using int64 = __INT64_TYPE__;

using uint8 = __UINT8_TYPE__;
using uint16 = __UINT16_TYPE__;
using uint32 = __UINT32_TYPE__;
using uint64 = __UINT64_TYPE__;

using real32 = float;
using real64 = double;



#define ASSERT_TYPE_SIZE(TYPE, SIZE) \
    static_assert(sizeof(TYPE) == SIZE, #TYPE " must be " #SIZE " bytes");

ASSERT_TYPE_SIZE(ichar8, 1);
ASSERT_TYPE_SIZE(uchar8, 1);
ASSERT_TYPE_SIZE(int8, 1);
ASSERT_TYPE_SIZE(uint8, 1);

ASSERT_TYPE_SIZE(char16, 2);
ASSERT_TYPE_SIZE(int16, 2);
ASSERT_TYPE_SIZE(uint16, 2);

ASSERT_TYPE_SIZE(char32, 4);
ASSERT_TYPE_SIZE(int32, 4);
ASSERT_TYPE_SIZE(uint32, 4);
ASSERT_TYPE_SIZE(real32, 4);

ASSERT_TYPE_SIZE(int64, 8);
ASSERT_TYPE_SIZE(uint64, 8);
ASSERT_TYPE_SIZE(real64, 8);

#undef ASSERT_TYPE_SIZE

}
