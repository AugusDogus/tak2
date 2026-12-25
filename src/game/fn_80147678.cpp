#include "port/types.h"
struct S { char p0[0xf4]; S32 state, next, on; };
extern "C" void fn_80147678(S* p)
{
    switch (p->state) {
    case 1: case 2: break;
    case 4: case 5: case 6: case 7: case 8: break;
    case 10: case 11: case 12: case 13: case 15: break;
    case 3: case 9:
        if (p->on) p->next = 0;
        break;
    }
}
