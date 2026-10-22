#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_VRET=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
#include "game/cross.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_803833EC[];
extern const F32 lbl_803833F0[];
}
struct Mesh { virtual void v(); };
typedef Vec3f* (Mesh::*VFn)(int);
static inline Vec3f Sub(const Vec3f* a, const Vec3f* b)
{
    return Vec3f(a->x - b->x, a->y - b->y, a->z - b->z);
}
// Polygon normal (area-weighted) from a fan of vertices delivered by a member-function callback.
extern "C" int fn_8027BEB8(char* mesh, int poly, Vec3f* out, VFn cb)
{
    Mesh* m = (Mesh*)mesh;
    Vec3f* O = (m->*cb)(poly);
    Vec3f acc(lbl_803833EC[0], lbl_803833EC[0], lbl_803833EC[0]);
    int found = 0;
    int off;
    unsigned start;
    if (poly) {
        off = poly * 0x1c;
        start = F(unsigned short, F(char*, F(char*, mesh, 4), 4) + off, -0xc);
    } else {
        start = 0;
        off = 0;
    }
    Vec3f* ring[3];
    unsigned i = start;
    int state = 0;
    while (i < F(unsigned short, F(char*, F(char*, mesh, 4), 4) + off, 0x10)) {
        unsigned short w = F(unsigned short, F(char*, F(char*, mesh, 4), 0x1c), i * 2);
        Vec3f* v = (m->*cb)(w & 0x7fff);
        ring[i % 3] = v;
        if (state == 2) {
            found = 1;
            Vec3f e1 = Sub(ring[(i - 2) % 3], v);
            Vec3f e2 = Sub(ring[(i - 1) % 3], O);
            Vec3f c = Cross(e1, e2);
            acc = Vec3f(acc.x + c.x, acc.y + c.y, acc.z + c.z);
            state = (F(unsigned short, F(char*, F(char*, mesh, 4), 0x1c), i * 2) >> 15) ^ 1;
        } else if (F(unsigned short, F(char*, F(char*, mesh, 4), 0x1c), i * 2) & 0x8000) {
            if (i != start) {
                found = 1;
                Vec3f e1 = Sub(ring[(i - 1) % 3], O);
                Vec3f e2 = Sub(ring[i % 3], O);
                Vec3f c = Cross(e1, e2);
                acc = Vec3f(acc.x + c.x, acc.y + c.y, acc.z + c.z);
            }
            state = 0;
        } else
            state++;
        i++;
    }
    if (state == 1) {
        Vec3f e1 = Sub(ring[(i - 1) % 3], O);
        Vec3f* vs = (m->*cb)(F(unsigned short, F(char*, F(char*, mesh, 4), 0x1c), start * 2) & 0x7fff);
        found = 1;
        Vec3f e2 = Sub(vs, O);
        Vec3f c = Cross(e1, e2);
        acc = Vec3f(acc.x + c.x, acc.y + c.y, acc.z + c.z);
    } else if (state == 2) {
        Vec3f* p2 = ring[(i - 2) % 3];
        Vec3f* vs = (m->*cb)(F(unsigned short, F(char*, F(char*, mesh, 4), 0x1c), start * 2) & 0x7fff);
        found = 1;
        Vec3f e1 = Sub(p2, vs);
        Vec3f e2 = Sub(ring[(i - 1) % 3], O);
        Vec3f c = Cross(e1, e2);
        acc = Vec3f(acc.x + c.x, acc.y + c.y, acc.z + c.z);
    }
    if (!found)
        return 0;
    float len = fn_8018CF54(acc.x * acc.x + acc.y * acc.y + acc.z * acc.z);
    float inv = lbl_803833F0[0] / len;
    *out = Vec3f(acc.x * inv, acc.y * inv, acc.z * inv);
    return 1;
}
