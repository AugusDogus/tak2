#include "port/types.h"
struct Vec4f { F32 x, y, z, w; Vec4f() {} Vec4f(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; } };
struct Vec3f { F32 x, y, z; Vec3f() {} Vec3f(float a, float b, float c) { x = a; y = b; z = c; } void Set(float a, float b, float c) { x = a; y = b; z = c; } Vec3f operator=(const Vec4f& v) { Set(v.x, v.y, v.z); return *this; } };
struct Cell { S32 z0[2]; GP(Vec3f) nrm[2]; char pad[0xe0 - 0x10]; void Add(Vec3f* p) { for (int k = 0; k < 2; k++) if (!nrm[k]) { nrm[k] = p; return; } } };
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; S32 size; S32 v34[3]; S32 nrmOff; };
struct VertBuf {
    GP(VbDesc) d;
    Vec3f& Pos(int i) { return *(Vec3f*)(d->data + i * d->stride); }
    Vec3f* Nrm(int i) { return (Vec3f*)(d->data + (i * d->stride + d->nrmOff)); }
};
struct Water {
    Cell* At(int i, int j) { return &cells[i + j * w]; }
    Vec4f Grid(int i, int j) { Vec4f r((float)i * dx, (float)j * dy, 0.0f, 0.0f); return r; }
    char pad[0x90]; GP(Cell) cells; S32 w, h; F32 dx, dy, idx, idy; VertBuf mesh; char padb0[0x20]; S32 fd0;
};
static inline void SetNrm(GP(Vec3f)* l, const Vec3f& v) {
    for (int k = 0; k < 2; k++) if (l[k]) *l[k] = v;
}
extern "C" int fn_802E42DC(Water* o, int a, int b)
{
    Vec3f up(0.0f, 0.0f, 1.0f);
    for (int j = 0; j < o->h; j++) {
        Vec4f p = o->Grid(a, j);
        Cell* ca = &o->cells[a + j * o->w];
        Cell* cb = &o->cells[b + j * o->w];
        o->mesh.Pos(a + j * o->w) = p;
        p = o->Grid(b, j);
        o->mesh.Pos(b + j * o->w) = p;
        if (o->fd0) {
            ca->Add(o->mesh.Nrm(a + j * o->w));
            cb->Add(o->mesh.Nrm(b + j * o->w));
            SetNrm(ca->nrm, up);
            SetNrm(cb->nrm, up);
        }
    }
    return 1;
}
