#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xa0]; S32 va0; S32 va4; S16 va8; S16 vaa; S16 vac; S16 vae; S16 vb0; S16 vb2; char b[4]; S32 vb8; };
extern "C" int fn_802D68E0(void* p);
extern "C" int BaseMenu__IsSelectable(char* o)
{
    O* p = (O*)o;
    int r;
    if (p->va0 || p->va4 || p->vaa || p->vb2 || p->vb8 || fn_802D68E0(o + 0x78)) r = 1;
    else r = 0;
    return r;
}
