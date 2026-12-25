#include "port/types.h"
#include "math/vec.h"
struct UV { F32 u, v; UV() {} };
struct Quad { F32 x, y, w, h, lo, hi, sx, sy; S32 flip; F32 t; };
struct Meter { S32 scene; Quad q; F32 target; S32 layer[3]; };
extern "C" {
int EffectHandle__SelectTextureSet(int);
void fn_80064218(Meter*, Quad*, Vec3f*, UV*);
int fn_8029F578(int, int, int, int, Vec3f*, UV*, int);
int fn_8029F8BC(int, int);
}
// Meter update: move the fill toward its target by at most 0.1 per call; rebuild the fill quad,
// and show the meter while the target is above 0 (owns its literals).
extern "C" void fn_8006462C(Meter* m)
{
    EffectHandle__SelectTextureSet(m->scene);
    float d = m->target - m->q.t;
    float ad = __builtin_fabsf(d);
    if (ad < 1e-07f) return;
float lim = 0.1f; float step; if (!(lim >= ad)) step = lim; else step = ad;
    if (!(d < 0.0f))
        m->q.t += step;
    else
        m->q.t -= step;
    Vec3f pos[4];
    UV uv[4];
    fn_80064218(m, &m->q, pos, uv);
    fn_8029F578(m->layer[0], 0x8000, 0x2000, 0x408, pos, uv, 0);
    if (!(m->target <= 0.0f)) {
        fn_8029F8BC(m->layer[0], 0xff);
        fn_8029F8BC(m->layer[1], 0xff);
        fn_8029F8BC(m->layer[2], 0xff);
    } else {
        fn_8029F8BC(m->layer[0], 0);
        fn_8029F8BC(m->layer[1], 0x7f);
        fn_8029F8BC(m->layer[2], 0x7f);
    }
}
