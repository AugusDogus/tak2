#include "port/types.h"
#include "math/vec.h"
struct M33 : Mtx33 {
    M33() {}
    // *this times the transpose of b
    M33 MulT(const M33& b) const
    {
        M33 t;
        t.m[0] = m[0] * b.m[0] + m[1] * b.m[1] + m[2] * b.m[2];
        t.m[1] = m[0] * b.m[3] + m[1] * b.m[4] + m[2] * b.m[5];
        t.m[2] = m[0] * b.m[6] + m[1] * b.m[7] + m[2] * b.m[8];
        t.m[3] = m[3] * b.m[0] + m[4] * b.m[1] + m[5] * b.m[2];
        t.m[4] = m[3] * b.m[3] + m[4] * b.m[4] + m[5] * b.m[5];
        t.m[5] = m[3] * b.m[6] + m[4] * b.m[7] + m[5] * b.m[8];
        t.m[6] = m[6] * b.m[0] + m[7] * b.m[1] + m[8] * b.m[2];
        t.m[7] = m[6] * b.m[3] + m[7] * b.m[4] + m[8] * b.m[5];
        t.m[8] = m[6] * b.m[6] + m[7] * b.m[7] + m[8] * b.m[8];
        return t;
    }
};
struct M4 {
    F32 m[16];
    M4() {}
    void Set(M33 a)
    {
        m[0] = a.m[0]; m[1] = a.m[1]; m[2] = a.m[2]; m[3] = 0.0f;
        m[4] = a.m[3]; m[5] = a.m[4]; m[6] = a.m[5]; m[7] = 0.0f;
        m[8] = a.m[6]; m[9] = a.m[7]; m[10] = a.m[8]; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
struct Box {
    char pad[0x10];
    Vec3f half;
    F32 radius;
    GP(M33) rot;
    GP(Vec3f) pos;
    const Vec3f& Pos() const { return *pos; }
};
struct Pair {
    char pad[0x18];
    GP(Box) a;
    GP(Box) b;
    U32 flags;
    char pad24[0x74 - 0x24];
    M4 rel;
    S32 count;
    char padb8[0x178 - 0xb8];
    Vec3f points[48];
    Vec3f axis;
    S32 f3c4;
    Vec3f pos;
    Vec3f normal;
};
extern "C" {
extern S32 lbl_80407024, lbl_80407028;
void fn_8022A118(Pair*, M4*, Vec3f*, Box*, int);
int Matrix__InvertOrthonormal(M4*, M4*);
void fn_8022AE00(Pair*);
int fn_801C877C(int, Vec3f*, Vec3f*, Vec3f*, Vec3f*);
}
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
static inline float Share(Pair* o)
{
    float t = o->a->radius + o->b->radius;
    if (!IsZero(t, o->a->radius)) t = o->a->radius / t;
    else t = 0.5f;
    return t;
}
// Contact point and normal of two boxes; the result is kept until flag 0x40 is cleared.
extern "C" void fn_8022B108(Pair* o, Vec3f* pos, Vec3f* normal)
{
    if (!(o->flags & 0x40)) {
        if (!(o->flags & 0x10)) {
            o->count = 0;
            if (!(o->flags & lbl_80407024)) {
o->rel.Set(o->a->rot->MulT(*o->b->rot));
                o->flags |= lbl_80407024;
            }
            M4 inv;
            fn_8022A118(o, &o->rel, &o->a->half, o->b, 8);
            Matrix__InvertOrthonormal(&o->rel, &inv);
            fn_8022A118(o, &inv, &o->b->half, o->a, 0);
            o->flags |= lbl_80407028;
        }
        if (!(o->flags & 0x20)) fn_8022AE00(o);
        if (o->count > 0) {
            o->f3c4 = fn_801C877C(o->count, o->points, &o->axis, &o->pos, &o->normal);
        } else {
            o->normal = o->axis;
            if (!Normalize(o->normal)) o->normal.Set(0.0f, 1.0f, 0.0f);
            float t = Share(o);
            o->pos = *o->a->pos + o->axis * t;
            o->f3c4 = 0;
        }
        o->flags |= 0x40;
    }
    *pos = o->pos;
    *normal = o->normal;
}
