#pragma once
#include "detail/config.hpp"


namespace prelude::type_utils
{

// cast any type of value to target type at compile time
template<class T> consteval auto& cast(const auto& value) { return static_cast<T>(value); }


// whether T and U are the same types
template<class T, class U>
inline constexpr bool is_same = false;
template<class T> inline constexpr bool is_same<T, T> = true;


// whether T and U... are the same types
template<class T, class... U>
inline constexpr bool is_any_same = (is_same<T, U> || ...);


// whether T is a class
template<class T>
constexpr bool is_class = __is_class(T);

// whether T is an enum
template<class T>
constexpr bool is_enum = __is_enum(T);

// whether T is an enum class
template<class T>
constexpr bool is_enum_class = __is_scoped_enum(T);


// get underlying type via compiler instrinct
template<class T> using EnumValueT = __underlying_type(T);

// get integral value of an enum class member
template<class EnumT, EnumValueT<EnumT> x>
EnumT enum_v = static_cast<EnumT>(x);


}
