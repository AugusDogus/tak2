#include "port/types.h"
#include "math/vec.h"
struct Hit { char pad[8]; Vec3f pos; Vec3f n; char p20[2]; U8 material; };
struct P {
    char p0[0x5ec]; S32 defMaterial; char p5f0[0x21e8]; F32 minSlope; char p27dc[0x50];
    S32 material; F32 height; Vec3f n; char p2840[4]; Vec3f pos; S32 steep;
    void SetGround(int s, int m) { steep = s; material = m; }
};
extern "C" void fn_8013C37C(P* p, Hit* q)
{
    p->n = q->n;
    Vec3f* n = &p->n;
    Vec3f d = p->pos - q->pos;
    p->height = (*n * d).Ref().Sum() / n->y;
    if (p->height < 0.0f) p->height = 0.0f;
    if (n->y > p->minSlope) p->SetGround(0, q->material);
    else p->SetGround(1, p->defMaterial);
}
