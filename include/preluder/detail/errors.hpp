#pragma once

#define ERROR constexpr const char*

namespace prelude::detail::error
{

ERROR NULL_POINTER = "unexpected null pointer occured";
ERROR MEMORY_ALLOC = "memory allocation failed";
ERROR INT_OVERFLOW = "signed integer overflow occured";

}

#undef ERROR
