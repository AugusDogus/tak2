#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
struct M4;
extern "C" M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
extern "C" int fn_8020E6CC(const M4*, M4*);     // inverse
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        fn_8000FBA0(this, &t);
    }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
    int Invert()
    {
        PORT_TEMP0(M4, t);
        if (!fn_8020E6CC(this, &t)) return 0;
        *this = t;
        return 1;
    }
};
extern "C" {
extern char lbl_80344EA0[], lbl_8037FE18[];
extern U32 lbl_80406FA4, lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4;
extern U32 lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
}
struct Flags {
    U32 v;
    void Set(U32 val, U32 mask) { v = (v & ~mask) | (val & mask); }
};
struct RayBoxPair;
struct Ray {
    S32 type;
    Vec3f start, dir;
    Flags flags;
    F32 t0, t1, t;
    GP(RayBoxPair) hits;
    S32 active;
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    Ray()
    {
        type = 1;
        Start().Set(0.0f, 0.0f, 0.0f);
        Dir().Set(1.0f, 0.0f, 0.0f);
        flags.v = 0;
        active = 0;
    }
    void Set(const Vec3f& s, const Vec3f& d) { start = s; dir = d; }
    // Sets the limit that belongs to the mode.
    void SetLimit(float v)
    {
        switch (flags.v & lbl_80406FD8) {
        case 0x10: t1 = v; break;
        case 0x20: t0 = v; break;
        case 0x30: t = v; break;
        }
    }
};
struct Pooled {
    GP(void) arena;
    S32 h4, h8, hc;
    GP(char) vt;
    Pooled(void* p) { vt = lbl_80344EA0; arena = p; }
    ~Pooled() { vt = lbl_80344EA0; }
};
struct Pair : Pooled {
    S32 kind;
    GP(Ray) ray;
    GP(void) box;
    Pair(void* p, char* v, int k, Ray* r, void* b) : Pooled(p) { kind = k; ray = r; box = b; vt = v; }
};
// Ray against an oriented box. While it is linked to the ray it holds the previous limit.
struct RayBoxPair : Pair {
    U32 flags;
    S32 hit, in, out;
    S32 face0; F32 r0; S32 face1; F32 r1;
    F32 pts[12];
    S32 linked;
    GP(RayBoxPair) next;
    F32 prevT;
    Vec3f point, normal;
    void Unlink()
    {
        if (linked) {
            Ray* r = ray;
            RayBoxPair* n = next;
            float v = prevT;
            if (r->active) {
                if (this == r->hits) {
                    r->hits = n;
                    r->SetLimit(v);
                }
            }
        }
    }
    RayBoxPair() : Pair(0, lbl_8037FE18, 1, 0, 0) { linked = 0; flags = 0; }
    ~RayBoxPair() { vt = lbl_8037FE18; Unlink(); }
};
struct Model { char pad[0x10]; M4 m; };
struct Obj { char pad[0x80]; GP(Model) model; char pad84[0x160 - 0x84]; GP(void) boxes; char pad164[8]; S32 ready; };
struct Node { M4 world; };
struct Emit { char pad[0x10]; Vec3f pos; Vec3f local; char pad28[0xc]; GP(Node) node; };
struct Seg { Vec3f start, dir; };
extern "C" {
extern Seg lbl_803D620C;   // last ray cast
void fn_80251F14(Obj*);
int fn_802C3820(void*, Ray*, RayBoxPair*);
Node* fn_802523B0(Obj*, int);
}
// Casts a ray at the boxes of the object; fills the hit position, the node and the position in the node.
extern "C" int fn_80286A2C(Obj* o, const Vec3f* start, const Vec3f* dir, Emit* e)
{
    void* boxes = o->boxes;
    if (!boxes) return 0;
    if (!o->ready) fn_80251F14(o);
    PORT_TEMP0(RayBoxPair, hit);
    lbl_803D620C.start = *start;
    lbl_803D620C.dir = *dir;
    PORT_TEMP0(Ray, ray);
    ray.flags.Set(lbl_80406FBC, lbl_80406FD4);
    ray.flags.Set(lbl_80406FAC, lbl_80406FD0);
    ray.t0 = 0.0f;
    ray.Set(*start, *dir);
    ray.flags.Set(lbl_80406FC0, lbl_80406FD8);
    ray.flags.Set(lbl_80406FA4, lbl_80406FD0);
    ray.flags.Set(lbl_80406FC4, lbl_80406FD8);
    ray.t1 = 1.0f;
    int i = fn_802C3820(boxes, &ray, &hit);
    if (i < 0) return 0;
    e->pos = hit.point;
    e->node = fn_802523B0(o, i);
    PORT_TEMP0(M4, w);
    w.Mul(e->node->world, o->model->m);
    if (!w.Invert()) {}   // tested without effect in retail (assert?): the branch shapes the code
    e->local = w.Transform(e->pos);
    return 1;
}
