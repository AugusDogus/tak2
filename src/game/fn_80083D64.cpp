#include "port/types.h"
#include "math/vec.h"
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetDiag(float a, float b, float c) {
        m[0] = a; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = b; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = c;
    }
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
};
// Collision box of the object (at +0x138): bounds and the length of the upper corner.
struct Aabb {
    Vec3f lo, hi;
    Aabb() {}
    void Set(const Vec3f& a, const Vec3f& b) { lo = a; hi = b; }
};
struct Box {
    S32 kind;
    Aabb b;
    F32 radius;
    void Set(const Aabb& s) {
        b.Set(s.lo, s.hi);
        radius = b.hi.Length();
        Box unused;   // no code, only its stack slot remains
    }
};
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
// The operand order (lower corner first) matters for the registers.
static inline Vec3f Extent(const Vec3f& a, const Vec3f& b) { return Vec3f(b.x - a.x, b.y - a.y, b.z - a.z); }
struct Mesh { char pad[0x14]; Vec3f lo, hi; };
struct LodSet { GP(Mesh) s0; GP(Mesh) s1; union { GP(Mesh) s2; F32 d0; }; F32 d1; };
struct Model {
    U8 b0, flags; U16 h2; char pad4[0x78 - 4]; union { GP(Mesh) mesh; GP(LodSet) lods; };
    // Mesh of the LOD used at distance d.
    Mesh* Lod(float d)
    {
        if (flags & 0x20) return 0;
        if (!(h2 & 4)) return mesh;
        if (!(d >= lods->d0)) return lods->s0;
        if (!(d >= lods->d1)) return lods->s1;
        return lods->s2;
    }
};
struct Bounds { S32 f0; Vec3f lo; Vec3f hi; };
struct Shape { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual Bounds* GetBounds(); };
struct Props { F32 density; S32 material; };
struct Kind { char pad[0x20]; Vec3f margin; };
// Vtable view of the body: keep it free of data after the first virtual.
struct Syncer {
    char pad0[0x30];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void Sync();
};
struct Body {
    char pad0[0x80]; GP(Model) model; char pad84[0x138 - 0x84];
    Box box;                                            // 0x138
    char pad158[0x190 - 0x158];
    char shape[0x19c - 0x190];                          // 0x190
    F32 mass, invMass; M33 inertia, invInertia;         // 0x19c, 0x1a0, 0x1a4, 0x1c8
    Vec3f worldCentre; M33 worldRot;                    // 0x1ec, 0x1f8
    char pad21c[0x2dc - 0x21c];
    Vec3f centre; M33 rot;                              // 0x2dc, 0x2e8
    char pad30c[0x348 - 0x30c]; S32 material; GP(GP(Kind)) kind;
    void SetLocal(const Vec3f& p, const M33& r) { centre = p; rot = r; ((Syncer*)this)->Sync(); }
    void SetWorld(const Vec3f& p, const M33& r) { worldCentre = p; worldRot = r; ((Syncer*)this)->Sync(); }
};
extern "C" int fn_802503A4(Body*, void*);

// Rigid body setup: base init, kind (+0x34c); with physical properties, derive the
// local box from the model bounds grown by the kind's margin (+0x138), reset
// centre/orientation (+0x2dc/+0x2e8 and +0x1ec/+0x1f8), then mass from density times the
// shape box volume (at least 0.7), inverse mass, and the diagonal box inertia tensor and its
// inverse (+0x1a4/+0x1c8); material id to +0x348.
extern "C" void fn_80083D64(Body* o, void* init, Props* props, GP(Kind)* kind)
{
    fn_802503A4(o, init);
    o->kind = kind;
    if (!props) return;
    Vec3f lo = o->model->Lod(0.0f)->lo;
    Vec3f hi = o->model->Lod(0.0f)->hi;
    Vec3f centre = (lo + hi) * 0.5f;
    Aabb b;
    Vec3f half = (hi - lo) * 0.5f;
    half += (*kind)->margin;
    b.hi = half;
    b.lo = Neg(half);
    o->box.Set(b);
    M33 id;
    id.SetIdentity();
    o->SetLocal(centre, id);
    o->SetWorld(centre, id);
    Bounds* bounds = ((Shape*)o->shape)->GetBounds();
    Vec3f d = Extent(((Shape*)o->shape)->GetBounds()->lo, bounds->hi);
    float mass = props->density * d.x * d.y * d.z;
    if (!(mass >= 0.7f)) mass = 0.7f;
    o->mass = mass;
    o->invMass = 1.0f / mass;
    float ix = mass * (d.y * d.y + d.z * d.z) * 0.083333336f, iy = mass * (d.x * d.x + d.z * d.z) * 0.083333336f, iz = mass * (d.x * d.x + d.y * d.y) * 0.083333336f;
    o->inertia.SetDiag(ix, iy, iz);
    o->invInertia.SetDiag(1.0f / ix, 1.0f / iy, 1.0f / iz);
    o->material = props->material;
}
