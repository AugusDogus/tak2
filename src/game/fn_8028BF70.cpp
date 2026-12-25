#include "port/types.h"
#include "game/vtab.h"
struct E { GP(E) next; S32 id; char s[1]; };
struct T { GP(E) head; S32 a; S32 b; S32 c; S32 d; S32 on; };
extern "C" {
int strlen(const char* s);
int strcmp(const char* a, const char* b);
E* EventNameRegistry__AllocateId(T* t, const char* s);
}
extern "C" int EventNameRegistry__ResolveId(T* t, const char* s)
{
    E* e = t->head;
    if (!s || s == (const char*)-1 || !strlen(s)) return t->c;
    for (; e; e = e->next)
        if (!strcmp(s, e->s)) break;
    if (!e) e = EventNameRegistry__AllocateId(t, s);
    return e->id;
}
