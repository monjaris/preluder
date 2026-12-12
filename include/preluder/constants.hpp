#pragma once
#include "detail/config.hpp"
#include "types.hpp"
namespace prelude::constants
{

using namespace types;


inline constexpr real32 PI32 = 3.1415927f;
inline constexpr real64 PI64 = 3.141592653589793;

inline constexpr uint8 UINT8_MAX = static_cast<uint8>(-1);
inline constexpr uint16 UINT16_MAX = static_cast<uint16>(-1);
inline constexpr uint32 UINT32_MAX = static_cast<uint32>(-1);
inline constexpr uint64 UINT64_MAX = static_cast<uint64>(-1);
inline constexpr usize USIZE_MAX = static_cast<usize>(-1);

inline constexpr int8  INT8_MAX  = static_cast<int8>(UINT8_MAX >> 1);
inline constexpr int16 INT16_MAX = static_cast<int16>(UINT16_MAX >> 1);
inline constexpr int32 INT32_MAX = static_cast<int32>(UINT32_MAX >> 1);
inline constexpr int64 INT64_MAX = static_cast<int64>(UINT64_MAX >> 1);
inline constexpr isize ISIZE_MAX = static_cast<isize>(USIZE_MAX >> 1);


}
