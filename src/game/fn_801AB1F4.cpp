#include "port/types.h"
struct P { S32 a, b; };
extern "C" void fn_801AB1F4(P* p)
{
    for (int i = 0; i < 19; i++) {
        p->a = p->b;
        p++;
    }
}
