#include "port/types.h"
#include "game/vtab.h"
struct T { GP(void) head; S32 a; S32 b; S32 c; S32 d; };
extern "C" {
void* fn_8028C168(T* t, int n);
void* fn_8028C0FC(T* t, const char* s, int n);
}
extern "C" void* fn_8028C074(T* t, const char* s)
{
    int n = t->d;
    int done = 0;
    do {
        if (!fn_8028C168(t, n)) done = 1;
        else n++;
    } while (!done);
    if (n > t->b) return 0;
    t->d = n + 1;
    return fn_8028C0FC(t, s, n);
}
