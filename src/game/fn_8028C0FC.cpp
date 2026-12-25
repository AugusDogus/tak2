#include "port/types.h"
#include "game/vtab.h"
struct E { GP(E) next; S32 id; char s[1]; };
struct T { GP(E) head; };
extern "C" {
int strlen(const char* s);
E* MemAlloc(int n, int a);
int strcpy(void* d, const char* s);
}
extern "C" E* EventNameRegistry__Insert(T* t, const char* s, int id)
{
    E* e = MemAlloc(strlen(s) + 13, 8);
    if (e) {
        e->id = id;
        strcpy(e->s, s);
        e->next = t->head;
        t->head = e;
    }
    return e;
}
