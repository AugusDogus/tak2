#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036E070[];
int fn_8008495C(char*, struct Def*);
int fn_8022944C(char*, char*, char*, int);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
struct Bounds {
    Vec3f c[2];
};
struct Def { char pad[0x20]; Vec3f size; };
struct Box { char p0[4]; Vec3f lo; Vec3f hi; F32 radius; char p20[0x28 - 0x20]; char b28[0x24]; char b4c[4]; };
struct Obj { char pad0[0x50]; GP(char) vt; S32 f54; char pad58[0x70 - 0x58]; Vec3f v70; Vec3f v7c; Box box; };
static inline void Extents(Obj* o, Bounds& b, Box* box, const Vec3f& lo, const Vec3f& hi)
{
    b.c[0] = lo; b.c[1] = hi;
    {
        Vec3f p = Abs(b.c[0]);
        Vec3f q = Abs(b.c[1]);
        o->box.hi = Max(p, q);
        o->box.lo = Neg(o->box.hi);
    }
    box->radius = o->box.hi.Length();
}
// Constructor from a definition: base, vtable, box object, and the extents (half the size) (owns its literals).
extern "C" char* fn_80074A4C(Obj* o, Def* d)
{
    fn_8008495C((char*)o, d);
    o->vt = lbl_8036E070;
    Bounds b;
    Box* box = &o->box;
    fn_8022944C((char*)box, o->box.b28, o->box.b4c, 0);
    o->f54 = 0;
    Zero(o->v70);
    Zero(o->v7c);
    Extents(o, b, box, Neg(d->size * 0.5f), d->size * 0.5f);
    return (char*)o;
}
