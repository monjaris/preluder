#include "include/shared.hpp"

using namespace type_utils;

int main()
{
    class Cat { void meow() { ::printf("meow.\n"); }; };

    enum Boolean { FALSE = 0, TRUE = !FALSE };

    enum class Color { RED = 1, GREEN = 2, BLUE = 3 };

    ::test(is_class<Cat>);
    ::test(is_enum<Boolean>);
    ::test(is_enum_class<Color>);
}
