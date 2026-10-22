#include "port/types.h"
#include "game/vtab.h"
struct E { GP(E) next; };
struct T { GP(E) head; S32 a; S32 b; S32 c; S32 d; };
extern "C" { void fn_801BAC74(void* p); }
extern "C" void fn_8028BFFC(T* t)
{
    E* e = t->head;
    if (e) do {
        E* nx = e->next;
        fn_801BAC74(e);
        e = nx;
    } while (e);
    int a = t->a;
    t->head = 0;
    t->d = a;
}
