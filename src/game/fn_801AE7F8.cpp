#include "port/types.h"
struct Chan { char d[0x4508]; };
struct Mix { S32 pad; S32 count; GP(Chan) chans[4]; };
extern "C" {
Chan* fn_801AE1C4(Chan*, int, Mix*);
}
extern "C" int CInputMgr_Init(Mix* m)
{
    for (int i = 0; i <= 3; i++) {
        m->chans[i] = fn_801AE1C4(new Chan, i, m);
        m->count++;
    }
    return 1;
}
