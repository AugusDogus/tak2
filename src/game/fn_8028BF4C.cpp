#include "port/types.h"
#include "game/vtab.h"
struct T { S32 head; S32 a; S32 b; S32 c; S32 d; S32 on; };
extern "C" void EventNameRegistry__Initialize(T* t, int a, int b, int c)
{
    t->a = a;
    t->b = b;
    t->c = c;
    t->head = 0;
    t->d = a;
    t->on = 1;
}
