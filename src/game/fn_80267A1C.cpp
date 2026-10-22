#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_80268854(void* o, int);
void* fn_8026837C(void* o);
char* fn_802640DC(void* p);
unsigned fn_8030C594(void);
}
// Sets the random delay (+0x24): at least half the base period (minimum 1) plus a random part.
extern "C" int fn_80267A1C(char* o, int pa4)
{
    int r = fn_80268854(o, pa4);
    if (r) {
        unsigned m;
        if (PORT_F(U32, fn_802640DC(fn_8026837C(o)), 0x1c) >> 1 > 1) m = PORT_F(U32, fn_802640DC(fn_8026837C(o)), 0x1c) >> 1;
        else m = 1;
        PORT_F(U32, o, 0x24) = m + fn_8030C594() % m;
    }
    return r;
}
