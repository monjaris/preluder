#include "include/shared.hpp"
#include "preluder/mem.hpp"

using mem::Allocator;

int main()
{
    TEST(mem::AllocatorConcept<mem::Allocator>);

    char* str = Allocator::Alloc<char>(434);

    // use `str`

    Allocator::Free<char>(str);
}
