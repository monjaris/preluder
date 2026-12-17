#include "include/shared.hpp"
#include "preluder/mem.hpp"

namespace {

struct Box {
    int v = 0;
    static inline int destroyed = 0;

    Box() = default;
    explicit Box(int x): v(x) {}
    ~Box() { ++destroyed; }
};

}


int main()
{
    alignas(Box) unsigned char buf[sizeof(Box)];
    auto* p = reinterpret_cast<Box*>(buf);

    mem::construct(p);
    TEST(p->v == 0);

    mem::destruct(p);
    TEST(Box::destroyed == 1);

    mem::construct(p, 42);
    TEST(p->v == 42);

    mem::destruct(p);
    TEST(Box::destroyed == 2);

    int x = 7;
    mem::construct(&x);
    TEST(x == 0);

    mem::construct(&x, 9);
    TEST(x == 9);

    mem::destruct(&x);
    TEST(x == 9);
}
