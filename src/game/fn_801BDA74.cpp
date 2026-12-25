#include "port/types.h"
extern "C" {
void fn_801BF34C(void*, S32*);
void DebugDraw__QueueLine(void*, void*, S32*);
}
extern "C" void fn_801BDA74(void* a, void* b, void* c)
{
    int t[2];
    fn_801BF34C(c, t);
    DebugDraw__QueueLine(a, b, t);
}
