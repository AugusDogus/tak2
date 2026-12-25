#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_804055D0;
extern GP(char) lbl_80405780;         // name table
int fn_80257444(char*, char*, int, int);
}
struct WorldObj { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void s17(); };

// Level-of-detail entry of a model for the view distance d: null when the model is hidden.
static inline char* Lod(char* m, float d)
{
    if (F(U8, m, 1) & 0x20) return 0;
    if (!(F(U16, m, 2) & 4)) return F(GP(char), m, 0x78);
    char* l = F(GP(char), m, 0x78);
    if (!(d >= F(F32, l, 8))) return F(GP(char), l, 0);
    if (!(d >= F(F32, l, 0xc))) return F(GP(char), l, 4);
    return F(GP(char), l, 8);
}
struct M33 {
    F32 m[9];
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    void SetDiag(float k)
    {
        m[0] = k; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = k; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = k;
    }
    M33& operator=(const M33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Box {
    Vec3f min, max;
    void Set(const Vec3f& a, const Vec3f& b) { min = a; max = b; }
};
struct BoxShape {
    S32 kind;
    Box box;
    F32 radius;
    // The optional margin is inferred: no caller here passes one, but its null default and the frame space
    // of its temporaries are in the retail code.
    void Set(const Vec3f& lo, const Vec3f& hi, const Vec3f* grow = 0)
    {
        box.Set(lo, hi);
        radius = box.max.Length();
        if (grow) {
            Vec3f g = *grow;
            box.Set(lo - g, hi + g);
        }
    }
};
struct Obj : WorldObj {
    char p34[0x138 - 0x34];
    BoxShape shape;
    char p158[0x19c - 0x158];
    F32 mass, invMass;
    M33 inertia, invInertia;
    Vec3f pos;
    M33 rot;
    char p21c[0x2dc - 0x21c];
    Vec3f pos2;
    M33 rot2;
    char p30c[0x348 - 0x30c];
    S32 material;
    F32 f34c, f350, f354;
    char p358[8];
    S32 f360;
    void SetGoal(const Vec3f& v, const M33& r) { pos = v; rot = r; s17(); }
    void SetXform(const Vec3f& v, const M33& r) { pos2 = v; rot2 = r; s17(); }
    void SetMass(float m) { mass = m; invMass = 1.0f / m; }
    void SetInertia(float k) { inertia.SetDiag(k); invInertia.SetDiag(1.0f / k); }
};

// Fit a bounding box (corners from the LOD node) to the model p: centre, half extents, identity frames,
// the "throne" sound handle and the two scale matrices (x10000 and its inverse).
extern "C" void fn_800A0B50(Obj* p)
{
    Vec3f lo = F(Vec3f, Lod(F(GP(char), p, 0x80), 0.0f), 0x14);
    Vec3f hi = F(Vec3f, Lod(F(GP(char), p, 0x80), 0.0f), 0x20);
    Box box;
    Vec3f half = (hi - lo) * 0.5f;
    box.max = half;
    box.min = Vec3f(-half.x, -half.y, -half.z);
    p->shape.Set(box.min, box.max);
    M33 id;
    Vec3f mid = (lo + hi) * 0.5f;
    id.SetIdentity();
    p->SetGoal(mid, id);
    p->SetXform(mid, id);
    lbl_804055D0 = 14.0f;
    char name[0x40] = "throne";
    p->material = fn_80257444(lbl_80405780, name, -1, 0x40);
    p->SetMass(10.0f);
    p->SetInertia(10000.0f);
    p->f360 = 0;
    p->f354 = p->f34c;
}
