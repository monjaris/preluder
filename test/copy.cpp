#include "include/shared.hpp"
#include "preluder/mem.hpp"
#include "preluder/utils.hpp"

int main()
{
    const types::char8* str = u8"Hello!";
    types::usize str_len = utils::strLen(str);

    types::char8 buf[24] = {};

    mem::copyAll(str, utils::strLen(str), buf);

    TEST(buf[0] == str[0]);
    TEST(buf[str_len] == str[str_len]);
}
