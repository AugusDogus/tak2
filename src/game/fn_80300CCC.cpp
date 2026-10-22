// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_ARGS=a2=1,a3=2
// ppcdiff-run: PPC_ARGS=a2=0,a3=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
// Specular-style highlight of water vertex `vi` in layer `layer` of the surface (o): the layer's light direction
// (+0x1d8, 0x60 bytes per layer, vector at +0x40) is mirrored about the normal n, dotted with the view vector v,
// and 2 * (dot^2 - 0.75) clamped to 0..1 is written to both texture coordinates of the vertex (layer mesh +0x1f0:
// stride +0x24, offset +0x44, data +0x2c). The fourth argument is unused.
extern "C" void fn_80300CCC(char* o, int layer, int vi, void* unused, Vec3f* n, Vec3f* v)
{
    F32* l = (F32*)(F(GP(char), o, 0x1d8) + layer * 0x60 + 0x40);
    float nx = n->x, ny = n->y, nz = n->z;
    float d = nx * l[0] + ny * l[1] + nz * l[2];
    d = d + d;
    float tx = nx * d - l[0], ty = ny * d - l[1], tz = nz * d - l[2];
    float e = tx * v->x + ty * v->y + tz * v->z;
    float h = e * e - 0.75f;
    h = h + h;
    float r;
    if (!OGe(h, 0.0f)) r = 0.0f;
    else if (!OLe(h, 1.0f)) r = 1.0f;
    else r = h;
    char* m = F(GP(char), o + layer * 4, 0x1f0);
    F32* uv = (F32*)(F(GP(char), m, 0x2c) + vi * F(S32, m, 0x24) + F(S32, m, 0x44));
    uv[0] = r;
    uv[1] = r;
}
