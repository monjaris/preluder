#include "include/shared.hpp"

int main()
{
    constexpr bool same = typeutils::is_same<
        std::size_t, types::usize
    >;

    ::test(same);
}
