#include "port/types.h"
#include "game/vtab.h"
struct E { GP(E) next; S32 id; char s[1]; };
struct T { GP(E) head; };
extern "C" {
int fn_80190E70(const char* s);
E* fn_801BA0CC(int n, int a);
void fn_80190DEC(void* d, const char* s);
}
extern "C" E* fn_8028C0FC(T* t, const char* s, int id)
{
    E* e = fn_801BA0CC(fn_80190E70(s) + 13, 8);
    if (e) {
        e->id = id;
        fn_80190DEC(e->s, s);
        e->next = t->head;
        t->head = e;
    }
    return e;
}
