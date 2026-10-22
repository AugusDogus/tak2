#include "port/types.h"
#include "game/vtab.h"
struct E { GP(E) next; S32 id; char s[1]; };
struct T { GP(E) head; S32 a; S32 b; S32 c; S32 d; S32 on; };
extern "C" {
int fn_80190E70(const char* s);
int fn_80190D44(const char* a, const char* b);
E* fn_8028C074(T* t, const char* s);
}
extern "C" int fn_8028BF70(T* t, const char* s)
{
    E* e = t->head;
    if (!s || s == (const char*)-1 || !fn_80190E70(s)) return t->c;
    for (; e; e = e->next)
        if (!fn_80190D44(s, e->s)) break;
    if (!e) e = fn_8028C074(t, s);
    return e->id;
}
