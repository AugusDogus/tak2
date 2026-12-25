#include "port/types.h"
struct N { U8 a[3]; U8 kid[4]; char r[24]; };
extern "C" void fn_803024AC(char*, U8, N*, U8);
extern "C" void fn_8030349C(char* p, int idx)
{
    N* e = &PORT_F(GP(N), p, 0x144)[idx];
    for (int i = 0; i < 4; i++) {
        U8 c = e->kid[i];
        if (c != 0xff)
            fn_8030349C(p, c);
        else
            fn_803024AC(p, idx, e, i);
    }
}
