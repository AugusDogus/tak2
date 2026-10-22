#include "port/types.h"
#include "math/vec.h"
#include "game/m9.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802503A4(char*, void*);
struct Body { char pad[0x30]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void Sync(); };
struct Box { S32 f0; Vec3f min; Vec3f max; };
struct Shape { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual Box* Bounds(); };
struct Props { F32 density; S32 material; };

// Model bounds of the LOD used at distance d (+0x80 model, +0x78 LOD table, +0x14/+0x20 min/max).
static inline char* Lod(char* m, float d)
{
    if (F(unsigned char, m, 1) & 0x20) return 0;
    if (!(F(unsigned short, m, 2) & 4)) return F(char*, m, 0x78);
    char* l = F(char*, m, 0x78);
    if (!(d >= F(float, l, 8))) return F(char*, l, 0);
    if (!(d >= F(float, l, 0xc))) return F(char*, l, 4);
    return F(char*, l, 8);
}
static inline void Identity(M9& m, float zero, float one)
{
    m.a = one; m.b = zero; m.c = zero;
    m.d = zero; m.e = one; m.f = zero;
    m.g = zero; m.h = zero; m.i = one;
}

// Rigid body setup: base init, collision shape (+0x34c); with physical properties, derive the
// local box from the model bounds grown by the shape's margin (+0x13c/+0x148, radius +0x154),
// reset centre/orientation (+0x2dc/+0x2e8 and +0x1ec/+0x1f8), then mass from density times the
// shape box volume (at least 0.7), inverse mass, and the diagonal box inertia tensor and its
// inverse (+0x1a4/+0x1c8); material id to +0x348 (owns its literals).
extern "C" void fn_80083D64(char* o, void* init, Props* props, GP(char)* shape)
{
    fn_802503A4(o, init);
    F(GP(char)*, o, 0x34c) = shape;
    if (!props) return;
    Vec3f lo = F(Vec3f, Lod(F(char*, o, 0x80), 0.0f), 0x14);
    Vec3f hi = F(Vec3f, Lod(F(char*, o, 0x80), 0.0f), 0x20);
    Vec3f centre = (lo + hi) * 0.5f;
    Vec3f half = (hi - lo) * 0.5f;
    half += F(Vec3f, *shape, 0x20);
    Vec3f mn, mx;
    mx = half;
    mn = Vec3f(-half.x, -half.y, -half.z);
    F(Vec3f, o, 0x13c) = mn;
    F(Vec3f, o, 0x148) = mx;
    F(float, o, 0x154) = F(Vec3f, o, 0x148).Length();
    F(Vec3f, o, 0x2dc) = centre;
    float zero = 0.0f, one = 1.0f;
    M9 id;
    Identity(id, zero, one);
    Cp(&F(M9, o, 0x2e8), &id);
    ((Body*)o)->Sync();
    F(Vec3f, o, 0x1ec) = centre;
    Cp(&F(M9, o, 0x1f8), &id);
    ((Body*)o)->Sync();
    Box* a = ((Shape*)(o + 0x190))->Bounds();
    Box* b = ((Shape*)(o + 0x190))->Bounds();
    Vec3f d = a->max - b->min;
    float mass = props->density * d.x * d.y * d.z;
    if (!(mass >= 0.7f)) mass = 0.7f;
    F(float, o, 0x19c) = mass;
    F(float, o, 0x1a0) = one / mass;
    M9& I = F(M9, o, 0x1a4);
    I.a = mass * (d.y * d.y + d.z * d.z) * 0.083333336f;
    I.b = zero; I.c = zero; I.d = zero;
    I.e = mass * (d.x * d.x + d.z * d.z) * 0.083333336f;
    I.f = zero; I.g = zero; I.h = zero;
    I.i = mass * (d.x * d.x + d.y * d.y) * 0.083333336f;
    M9& J = F(M9, o, 0x1c8);
    J.a = one / I.a;
    J.b = zero; J.c = zero; J.d = zero;
    J.e = one / I.e;
    J.f = zero; J.g = zero; J.h = zero;
    J.i = one / I.i;
    F(int, o, 0x348) = props->material;
}
