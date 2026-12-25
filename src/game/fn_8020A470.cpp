#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct M4;
extern "C" {
float fn_8018D424(float x);              // sinf
float fn_8018D25C(float x);              // cosf
int fn_8000FBA0(M4*, const M4*);         // out a1=16 in a2=16   4x4 copy
}
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotY(float a) {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    // *this = *this * r
    void Mul(const M33& r)
    {
        PORT_TEMP0(M33, t);
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        *this = t;
    }
    M33& Ref() { return *this; }
    void RotateY(float a) { M33 t; t.Ref().SetRotY(a); Mul(t); }
};
inline Vec3f operator*(const Vec3f& v, const M33& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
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
    void SetRotX(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
};


// 4x4 times 3x3 rotation, affine
static inline M4 operator*(const M4& a, const M33& b)
{
    PORT_TEMP0(M4, r);
    float x0 = a.m[0][0], y0 = a.m[0][1], z0 = a.m[0][2];
    r.m[0][0] = x0 * b.m[0] + y0 * b.m[3] + z0 * b.m[6];
    r.m[0][1] = x0 * b.m[1] + y0 * b.m[4] + z0 * b.m[7];
    r.m[0][2] = x0 * b.m[2] + y0 * b.m[5] + z0 * b.m[8];
    r.m[0][3] = 0.0f;
    float x1 = a.m[1][0], y1 = a.m[1][1], z1 = a.m[1][2];
    r.m[1][0] = x1 * b.m[0] + y1 * b.m[3] + z1 * b.m[6];
    r.m[1][1] = x1 * b.m[1] + y1 * b.m[4] + z1 * b.m[7];
    r.m[1][2] = x1 * b.m[2] + y1 * b.m[5] + z1 * b.m[8];
    r.m[1][3] = 0.0f;
    float x2 = a.m[2][0], y2 = a.m[2][1], z2 = a.m[2][2];
    r.m[2][0] = x2 * b.m[0] + y2 * b.m[3] + z2 * b.m[6];
    r.m[2][1] = x2 * b.m[1] + y2 * b.m[4] + z2 * b.m[7];
    r.m[2][2] = x2 * b.m[2] + y2 * b.m[5] + z2 * b.m[8];
    r.m[2][3] = 0.0f;
    float x3 = a.m[3][0], y3 = a.m[3][1], z3 = a.m[3][2];
    r.m[3][0] = x3 * b.m[0] + y3 * b.m[3] + z3 * b.m[6];
    r.m[3][1] = x3 * b.m[1] + y3 * b.m[4] + z3 * b.m[7];
    r.m[3][2] = x3 * b.m[2] + y3 * b.m[5] + z3 * b.m[8];
    r.m[3][3] = 1.0f;
    return r;
}
static inline Vec3f operator*(float s, const Vec3f& v) { return Vec3f(v.x * s, v.y * s, v.z * s); }
static inline Vec3f GetRow(const M4& M, int i) { return Vec3f(M.m[i][0], M.m[i][1], M.m[i][2]); }
static inline void SetRow(M33& M, int i, const Vec3f& v) { M.m[i * 3] = v.x; M.m[i * 3 + 1] = v.y; M.m[i * 3 + 2] = v.z; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
struct TypeId { S32 id, mask; };
struct Thing {
    S32 flags;                   // 0x000
    char pad4[0x30 - 4];
    VS8(a) VS8(b) VS4(c)
    virtual void Moved();
};
struct Actor : Thing {
    Vec3f pos;                   // 0x034
    M33 rot;                     // 0x040
    char pad64[0x248 - 0x64];
    S32 f248;                    // 0x248
    char pad24c[0x250 - 0x24c];
    S32 active;                  // 0x250
    char pad254[0x2a0 - 0x254];
    Vec3f ang;                   // 0x2a0
    char pad2ac[0x3b8 - 0x2ac];
    GP(Actor) parent;            // 0x3b8
    U8 node;                     // 0x3bc
    char pad3bd[0x3c0 - 0x3bd];
    F32 blend;                   // 0x3c0
    Vec3f offset;                // 0x3c4
    F32 yaw;                     // 0x3d0
    char pad3d4[0x3d8 - 0x3d4];
    S32 useNode;                 // 0x3d8
    Vec3f turn;                  // 0x3dc
};
extern "C" {
extern TypeId lbl_803C5D1C[2];
Vec3f fn_8023BF5C(Actor* a, int node);
Vec3f fn_8023BE98(Actor* a, int node);
void* fn_8023B9D0(Actor* a, int node);
int fn_802AF788(void*, M4*);             // out a2=16
void fn_80250C5C(Actor*, int);
void fn_802083D0(Actor*, int, int);
}
static inline bool Is(const Actor* a, const TypeId& t) { return (a->flags & t.mask) == t.id; }
// Moves an actor that is attached to a node of its parent.
extern "C" void fn_8020A470(Actor* o)
{
    if (!o->active) return;
    if (o->parent) {
        M33& rot = o->rot;
        rot = o->parent->rot;
        rot.RotateY(o->yaw);
        Vec3f off = o->offset * o->rot;
        Vec3f at;
        if (o->blend == 0.0f) at = fn_8023BF5C(o->parent, o->node);
        else if (o->blend == 1.0f) at = fn_8023BE98(o->parent, o->node);
        else at = fn_8023BF5C(o->parent, o->node) + o->blend * (fn_8023BE98(o->parent, o->node) - fn_8023BF5C(o->parent, o->node));
        o->pos = at + off;
        if (o->useNode) {
            PORT_TEMP0(M4, w);
            fn_802AF788(fn_8023B9D0(o->parent, o->node), &w);
            PORT_TEMP0(M4, m);
            m = w * o->parent->rot;
            const Vec3f& a = o->turn;
            { PORT_TEMP0(M4, t); M4& r = t; r.SetRotX(a.x); m.Mul(r, m); }
            { PORT_TEMP0(M4, t); M4& r = t; r.SetRotZ(a.z); m.Mul(r, m); }
            { PORT_TEMP0(M4, t); M4& r = t; r.SetRotY(a.y); m.Mul(r, m); }
            SetRow(o->rot, 0, GetRow(m, 0));
            SetRow(o->rot, 1, GetRow(m, 1));
            SetRow(o->rot, 2, GetRow(m, 2));
        }
        o->Moved();
        if (Is(o->parent, lbl_803C5D1C[0])) {
            o->ang = o->parent->ang;
            AddY(o->ang, o->yaw);
        }
    }
    fn_80250C5C(o, o->f248);
    fn_802083D0(o, 0, 0);
    o->f248 = 0;
}
