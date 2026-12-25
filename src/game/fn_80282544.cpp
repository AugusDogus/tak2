#include "port/types.h"
struct H { U16 count; U16 pad; GP(char) p4; GP(char) p8; };
struct Q { U16 pad; U16 flags; S32 f4; };
extern "C" { extern S32 lbl_80405810; }
extern "C" int Database__LoadChunk259(void* p, Q* q, GP(void)* a, GP(void)* b)
{

    if (lbl_80405810) {
        q->flags |= 1;
        *a = 0;
        *b = 0;
    } else {
        q->flags &= ~1;
        lbl_80405810 = 1;
        *a = p;
        *b = (void*)q->f4;
    }
    return 1;
}
