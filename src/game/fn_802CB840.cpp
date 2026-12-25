#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x10]; GP(void) vt; char b[0xac]; S32 vc0; char c[0x394]; F32 f458; F32 f45c; F32 f460; S32 v464; S32 v468; S32 v46c; S32 v470; S32 v474; S32 v478; S32 v47c; S32 v480; S32 v484; S32 v488; S32 v48c; S32 v490; S32 v494; S32 v498; S32 v49c; S32 v4a0; };
extern "C" {
extern char DebugMenu__vtable[];
extern GP(O) lbl_80405930;
extern F32 lbl_803850E0[], lbl_803850E4[];
O* GameMenu__ctor(O* o);
}
static inline void Inline1(F32* p, float v) { *p = v; }
static inline void Inline2(S32* p, int v) { *p = v; }
static inline void Inline1(O* o, int m, int z) { o->v468 = m; Inline2(&o->v49c, z); o->v470 = m; o->v478 = m; o->v480 = m; o->v488 = m; o->v490 = m; }
extern "C" O* DebugMenu__ctor(O* o)
{
    GameMenu__ctor(o);
    O* g = lbl_80405930;
    o->vt = DebugMenu__vtable;
    int t1 = g == 0; if (t1) lbl_80405930 = o;
    float a = 0.0f;
    int z = 0;
    float b = 1.0f;
    int m = -1;
     o->vc0 = z; o->f458 = a; o->f460 = a;
    Inline1(&o->f45c, b);
    
    
    
    
    o->v464 = z;
    o->v46c = z;
    o->v474 = z;
    o->v47c = z;
    o->v484 = z;
    o->v48c = z;
    o->v494 = z;
    Inline1(o, m, z);
    o->v498 = m; o->v4a0 = m;
    return o;
}
