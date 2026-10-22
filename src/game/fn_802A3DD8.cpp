#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Rec { V3 p; V3 d; F32 f18; char pad[0x24 - 0x1c]; F32 len; F32 t; char pad2[0x30 - 0x2c]; };
struct O { char pad[0x34]; GP(Rec) recs; S32 cap; S32 cur; F32 ft; };
extern "C" {
extern const F32 lbl_803840F0[];
extern const F32 lbl_803840F4[];
extern const F32 lbl_803840F8[];
extern const F32 lbl_803840FC[];
float fn_8018CF54(float);
void fn_802A3FD0(O*, Rec*, Rec*);
}
extern "C" void fn_802A3DD8(O* o, V3* p, float dt)
{
    Rec* prev = o->recs + o->cur;
    o->cur = o->cur + 1;
    if (!(o->cur < o->cap))
        o->cur = 0;
    V3 s(p[0].x + p[1].x, p[0].y + p[1].y, p[0].z + p[1].z);
    V3 m(s.x * lbl_803840F0[0], s.y * lbl_803840F0[0], s.z * lbl_803840F0[0]);
    Rec* r = o->recs + o->cur;
    r->p = m;
    V3 d(p[0].x - r->p.x, p[0].y - r->p.y, p[0].z - r->p.z);
    r->d = d;
    V3 sq(r->d.x * r->d.x, r->d.y * r->d.y, r->d.z * r->d.z);
    float len = fn_8018CF54(sq.x + sq.y + sq.z);
    r->len = len;
    if (len != lbl_803840F4[0]) {
        float k = lbl_803840F8[0] / len;
        V3 n(r->d.x * k, r->d.y * k, r->d.z * k);
        r->d = n;
    }
    r->t = o->ft + dt;
    r->f18 = lbl_803840FC[0];
    fn_802A3FD0(o, prev, r);
}
