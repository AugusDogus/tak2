#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036E070[];
void fn_8008495C(char*);
void fn_8022944C(char*, char*, char*, int);
}
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabs(v.x), __builtin_fabs(v.y), __builtin_fabs(v.z)); }
static inline float Max(float a, float b) { return a > b ? a : b; }
static inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
struct Def { char pad[0x20]; Vec3f size; };
struct Obj { char pad0[0x54]; S32 f54; char pad58[0x70 - 0x58]; Vec3f v70; Vec3f v7c; char box[0x8c - 0x88]; Vec3f lo; Vec3f hi; };
// Constructor from a definition: base, vtable, box object, and the extents (half the size) (owns its literals).
extern "C" char* fn_80074A4C(char* o, Def* d)
{
    fn_8008495C(o);
    F(char*, o, 0x50) = lbl_8036E070;
    Vec3f c[2];
    char* box = o + 0x88;
    fn_8022944C(box, o + 0xb0, o + 0xd4, 0);
    Obj* b = (Obj*)o;
    b->f54 = 0;
    b->v70 = Vec3f(0.0f, 0.0f, 0.0f);
    b->v7c = Vec3f(0.0f, 0.0f, 0.0f);
    c[0] = Neg(d->size * 0.5f);
    c[1] = d->size * 0.5f;
    b->hi = Max(Abs(c[0]), Abs(c[1]));
    b->lo = Neg(b->hi);
    F(float, box, 0x1c) = b->hi.Length();
    return o;
}
