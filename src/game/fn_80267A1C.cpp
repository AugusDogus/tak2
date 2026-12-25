#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int Voice__PlayChannel(void* o, int);
void* fn_8026837C(void* o);
char* fn_802640DC(void* p);
unsigned rand(void);
}
// Sets the random delay (+0x24): at least half the base period (minimum 1) plus a random part.
extern "C" int Voice3D__PlayChannel(char* o, int pa4)
{
    int r = Voice__PlayChannel(o, pa4);
    if (r) {
        unsigned m;
        if (PORT_F(U32, fn_802640DC(fn_8026837C(o)), 0x1c) >> 1 > 1) m = PORT_F(U32, fn_802640DC(fn_8026837C(o)), 0x1c) >> 1;
        else m = 1;
        PORT_F(U32, o, 0x24) = m + rand() % m;
    }
    return r;
}
