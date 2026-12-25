#include "port/types.h"
#include "game/vtab.h"
struct E { GP(E) next; };
struct T { GP(E) head; S32 a; S32 b; S32 c; S32 d; };
extern "C" { int MemFree(void* p); }
extern "C" void EventNameRegistry__Clear(T* t)
{
    E* e = t->head;
    if (e) do {
        E* nx = e->next;
        MemFree(e);
        e = nx;
    } while (e);
    int a = t->a;
    t->head = 0;
    t->d = a;
}
