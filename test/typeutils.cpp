#include "include/shared.hpp"

using namespace typeutils;

int main()
{
    class Cat { void meow() { ::printf("meow.\n"); }; };

    enum Boolean { FALSE = 0, TRUE = !FALSE };

    enum class Color { RED = 1, GREEN = 2, BLUE = 3 };


    TEST(is_class<Cat>);
    TEST(is_enum<Boolean>);
    TEST(is_enum_class<Color>);
}
