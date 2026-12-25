#include "port/types.h"
#include "game/vtab.h"
struct T { GP(void) head; S32 a; S32 b; S32 c; S32 d; };
extern "C" {
void* EventNameRegistry__FindById(T* t, int n);
void* EventNameRegistry__Insert(T* t, const char* s, int n);
}
extern "C" void* EventNameRegistry__AllocateId(T* t, const char* s)
{
    int n = t->d;
    int done = 0;
    do {
        if (!EventNameRegistry__FindById(t, n)) done = 1;
        else n++;
    } while (!done);
    if (n > t->b) return 0;
    t->d = n + 1;
    return EventNameRegistry__Insert(t, s, n);
}
