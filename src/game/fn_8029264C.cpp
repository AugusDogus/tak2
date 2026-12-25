#include "port/types.h"
#include "game/vtab.h"
struct P { char a[0x130]; F32 c0[3]; F32 c1[3]; };
struct O { char a[0xc]; GP(P) p; char b[0x4c]; F32 k; char c[0x44]; U8 rgb[3]; };
extern "C" int Particle__UpdateColor(O* o, float t)
{
    P* p = o->p;
    float k = o->k;
    float* a = p->c0;
    float* b = p->c1;
    o->rgb[0] = (int)(k * (t * (a[0] - b[0]) + b[0]));
    o->rgb[1] = (int)(k * (t * (a[1] - b[1]) + b[1]));
    o->rgb[2] = (int)(k * (t * (a[2] - b[2]) + b[2]));
}
