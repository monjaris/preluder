#include "include/shared.hpp"

int main()
{
    constexpr bool same = type_utils::is_same<
        std::size_t, types::usize
    >;

    ::test(same);
}
