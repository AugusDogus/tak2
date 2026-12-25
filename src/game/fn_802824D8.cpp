#include "port/types.h"
struct H { U16 count; U16 pad; GP(char) p4; GP(char) p8; };
struct Q { U16 pad; U16 flags; S32 f4; };
extern "C" { extern S32 lbl_8040580C; }
extern "C" int Database__LoadChunk257(H* p, Q* q, GP(void)* a, GP(void)* b)
{
    char* bb = (char*)p + 0xc;
    p->p4 = bb;
    p->p8 = bb + p->count * 17;
    if (lbl_8040580C) {
        q->flags |= 1;
        *a = 0;
        *b = 0;
    } else {
        q->flags &= ~1;
        lbl_8040580C = 1;
        *a = p;
        *b = (void*)q->f4;
    }
    return 1;
}
