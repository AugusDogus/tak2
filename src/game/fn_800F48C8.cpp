#include "port/types.h"
#include "math/vec.h"
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void Identity(Mtx33& r)
{
    r.m[0] = 1.0f; r.m[1] = 0.0f; r.m[2] = 0.0f;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = 0.0f; r.m[7] = 0.0f; r.m[8] = 1.0f;
}

struct Bounds { Vec3f lo, hi; };
// Collision box, placed by a rotation and a position kept by its owner.
struct Shape {
    S32 kind;
    Vec3f lo, hi;
    F32 radius;
    char p20[0x64 - 0x20];
    void Fit(const Bounds* b)
    {
        if (b) {
            {
                float y = __builtin_fabsf(b->lo.y);
                Vec3f p(__builtin_fabsf(b->lo.x), y, __builtin_fabsf(b->lo.z));
                Vec3f q = Abs(b->hi);
                hi = Max(p, q);
                lo = Neg(hi);
            }
            radius = hi.Length();
        }
    }
};
struct Crumb { S32 used; Vec3f pos; S32 serial; };
extern "C" {
extern char FollowCamera__vtable[];              // vtable
extern Crumb lbl_803C60B0[40];           // breadcrumbs
int fn_8022944C(Shape*, Mtx33*, Vec3f*, int);
void* memset(void*, int, unsigned long);
}
// Camera that follows the player.
struct FollowCamera {
    S32 f0, f4, f8;
    GP(char) vt;
    S32 target;                          // 0x10
    U32 flags;
    Vec3f f18, f24, pos, focus, prevFocus, f54;    // 0x18, 0x24, 0x30, 0x3c, 0x48, 0x54
    F32 f60;
    Vec3f offset, f70, f7c;              // 0x64
    char p88[0xb4 - 0x88];
    S32 fb4, fb8;
    F32 fbc;
    char pc0[4];
    F32 fc4, fc8, fcc, fd0;
    char pd4[4];
    F32 fd8, bank, yaw, fe4, fe8, fec, ff0, ff4, ff8, dist, f100, height;
    char p108[4];
    S32 f10c, f110;
    char p114[4];
    S32 f118, f11c;
    char p120[4];
    S32 f124, f128;
    char p12c[0x134 - 0x12c];
    F32 f134;
    S32 f138;
    char p13c[4];
    S32 f140;
    F32 f144, f148, f14c, f150;
    char p154[0x160 - 0x154];
    F32 f160, f164, f168;
    S32 f16c;
    Vec3f f170, f17c;
    F32 f188;
    char p18c[4];
    S32 f190, step, cursor, serial;
    Bounds bounds;                       // 0x1a0
    Vec3f half, centre;                  // 0x1b8, 0x1c4
    Mtx33 rot;                           // 0x1d0
    Shape shape;                         // 0x1f4
    S32 f258;
    F32 reach;
};
// Constructor: zeroed state, default tuning (distance -3.25, limits 16 and 20), a box of half size 0.5 with its
// radius, and the reach (distance and height together, at least 3.5).
extern "C" FollowCamera* FollowCamera__ctor(FollowCamera* o)
{
    o->f0 = 0;
    o->f4 = 0;
    o->f8 = 0;
    o->vt = FollowCamera__vtable;
    fn_8022944C(&o->shape, &o->rot, &o->centre, 0);
    Bounds* b = &o->bounds;
    o->target = 0;
    Zero(o->f18);
    Zero(o->f24);
    o->pos.Set(0.0f, 2.0f, -2.0f);
    o->fb4 = 9;
    o->cursor = -1;
    o->fc4 = 0.0f;
    o->yaw = 0.0f;
    o->flags = 0;
    o->serial = 0;
    Zero(o->focus);
    Zero(o->offset);
    o->fd8 = 0.0f;
    o->bank = 0.0f;
    o->fe4 = 0.0f;
    Zero(o->prevFocus);
    Zero(o->f54);
    o->fec = 16.0f;
    o->ff4 = 20.0f;
    o->f150 = 0.45f;
    o->f134 = -10000.0f;
    float base = -3.25f;
    float nearer = base + 0.7f;
    float farther = base + -0.3f;
    float half = 0.5f;
    o->dist = base;
    o->f100 = farther;
    o->fcc = base;
    o->f144 = base;
    o->fd0 = farther;
    o->f160 = base;
    o->ff8 = nearer;
    o->f14c = 0.75f;
    o->f60 = 0.0f;
    o->ff0 = 0.0f;
    o->f190 = 0;
    o->fbc = 0.0f;
    o->fe8 = 0.0f;
    o->f258 = 0;
    o->f140 = 0;
    o->f148 = half;
    o->height = 0.5f;
    o->f138 = 0;
    o->fc8 = 0.5f;
    o->f164 = 0.5f;
    o->f168 = 0.75f;
    o->step = 0;
    Zero(o->f7c);
    Zero(o->f70);
    o->f16c = 1;
    o->f188 = 5.0f;
    o->f110 = 0;
    o->f11c = 0;
    o->f128 = 0;
    o->f10c = 0;
    o->f118 = 0;
    o->f124 = 0;
    Zero(o->f17c);
    Zero(o->f170);
    o->fb8 = -1;
    memset(lbl_803C60B0, 0, sizeof(lbl_803C60B0));
    Identity(o->rot);
    o->half.Set(0.5f, 0.5f, 0.5f);
    b->lo = Neg(o->half);
    b->hi = o->half;
    o->shape.Fit(b);
    o->reach = sqrtf(o->dist * o->dist + o->height * o->height);
    if (!(o->reach >= 3.5f)) o->reach = 3.5f;
    return o;
}
