// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-plain: off random inputs alias self, the point records and the inputs
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_80406F68;           // pi
float fn_8018C24C(float, float);         // atan2f
int fn_80293088(const char*, Vec3f*, int, int, int, int, int, int, int);   // spawn an effect
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline Vec3f Min(const Vec3f& a, const Vec3f& b) { return Vec3f(Min(a.x, b.x), Min(a.y, b.y), Min(a.z, b.z)); }
static inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
static inline void SubY(Vec3f& v, float y) { v.y -= y; }
static inline float Heading(const Vec3f& from, const Vec3f& to) { return Atan2(to.x - from.x, to.z - from.z); }
struct Box {
    Vec3f lo, hi;
    void Add(const Vec3f& p) { lo = Min(p, lo); hi = Max(p, hi); }
};
struct Bone { char p0[0xac]; F32 len; };
struct Node { char p0[0xd8]; GP(Bone) bone; };
struct Joint { GP(Node) node; char p4[0x28 - 4]; Vec3f pos; };       // 0x34 bytes
struct Chain {
    char p0[8];
    S32 count;               // +0x08 joints
    GP(Joint) joints;        // +0x0c
    char p10[0x1c - 0x10];
    Box box;                 // +0x1c bounding box
    char p34[0x7c - 0x34];
    GP(Vec3f) rest;          // +0x7c copy of the joint positions
    char p80[0x90 - 0x80];
    Vec3f a, b;              // +0x90, +0x9c ends
    F32 len;                 // +0xa8
    F32 yaw;                 // +0xac
    char pb0[0xbc - 0xb0];
    F32 mark;                // +0xbc place of the marker, 0..1
    S32 marker;              // +0xc0
    Vec3f markPos;           // +0xc4
    Joint* At(int i) { return &joints[i]; }
    // Bounding box of the joints.
    void Bound()
    {
        box.lo = joints[0].pos;
        box.hi = joints[0].pos;
        for (int i = 1; i < count; i++) box.Add(joints[i].pos);
    }
};
// Hangs the chain between two points (without a second one: 10 units along x and 3 down), spreads its joints evenly
// with the length of the last bone as margin, collects their bounding box and rest positions, and spawns the marker.
extern "C" void fn_800AEEE8(Chain* o, Vec3f* a, Vec3f* b)
{
    o->a = *a;
    o->b = *b;
    if (o->b.x == 3.39e38f) {
        o->b = o->a;
        o->b.x += 10.0f;
        SubY(o->b, 3.0f);
    }
    int i;
    int last = o->count - 1;
    float end = o->joints[last].node->bone->len;
    Vec3f d = o->b - o->a;
    Vec3f u = d;
    u.Normalize();
    u *= end;
    d -= u;
    d *= (1.0f / (float)(o->count - 2));
    Vec3f p = o->a;
    for (i = 0; i < o->count - 1; i++) {
        o->At(i)->pos = p;
        p += d;
    }
    o->At(o->count - 1)->pos = o->b;
    o->Bound();
    o->rest = new Vec3f[o->count];
    for (i = 0; i < o->count; i++) o->rest[i] = o->At(i)->pos;
    o->len = (o->b - o->a).Ref().Length();
    o->yaw = Heading(o->a, o->b);
    if (o->mark < 0.0f || !(o->mark <= 1.0f)) o->mark = 0.0f;
    if (o->mark != 0.0f) {
        o->markPos = o->a + (o->b - o->a) * o->mark;
        o->marker = fn_80293088("ZipLineIndicator", &o->markPos, 0, 0, 0, 0, 0, 0, -1);
    }
}
