#include "port/types.h"
#include "math/vec.h"
struct UV { F32 u, v; UV() {} };
struct Quad { F32 x, y, w, h, lo, hi, sx, sy; S32 flip; F32 t; };
struct Meter { S32 scene; Quad q; F32 target; S32 layer[3]; };
extern "C" {
int EffectHandle__SelectTextureSet(int);
void fn_80064218(Meter*, Quad*, Vec3f*, UV*);
void fn_80064324(Meter*, Quad*, Vec3f*, UV*);
void fn_800643E4(Meter*, Quad*, Vec3f*, UV*);
int fn_8029F2E4(int, int, int, int, Vec3f*, UV*, int, int);
int fn_8029F8BC(int, int);
}
// Create the meter's three layers (fill, frame, marker image id) at (x, y) with scale (sx, sy).
extern "C" void fn_800644B4(Meter* m, int id, float x, float y, float sx, float sy)
{
    EffectHandle__SelectTextureSet(m->scene);
    Vec3f pos[4];
    UV uv[4];
    m->q.x = x;
    m->q.y = y;
    m->q.sx = sx;
    m->q.sy = sy;
    fn_80064218(m, &m->q, pos, uv);
    m->layer[0] = fn_8029F2E4(0x1b, 0x8000, 0x2000, 0x408, pos, uv, 0, -1);
    fn_80064324(m, &m->q, pos, uv);
    m->layer[1] = fn_8029F2E4(0x1a, 0x8000, 0x2001, 0x408, pos, uv, 0, -1);
    fn_800643E4(m, &m->q, pos, uv);
    m->layer[2] = fn_8029F2E4(id, 0x8000, 0x2002, 0x408, pos, uv, 0, -1);
    fn_8029F8BC(m->layer[0], 0);
    fn_8029F8BC(m->layer[1], 0x7f);
    fn_8029F8BC(m->layer[2], 0x7f);
}
