#include "port/types.h"
#include "math/vec.h"
#include "game/alloc.h"
struct M4;
extern "C" {
char* ts_PopActor(void*, void*, int);          // script object argument
char* ts_PopString(void*, void*, S32*);         // script string argument (own flag out) out a3=1 in a3=0
float ts_PopFloat(void*, void*);               // script float argument
struct Node* fn_8023B9F8(char*, char*);        // node of an object by name
int fn_8020EB48(M4*, Vec3f*);                 // matrix -> Euler angles; out a2=3
float sinf(float);                      // sinf
float cosf(float);                      // cosf
void Bone__MarkTransformDirty(struct Node*);                // node transform changed
int Mtx44_Copy(M4*, const M4*);               // out-of-line copy of operator=; out a1=16
}
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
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
        Mtx44_Copy(this, &t);
    }
    M4 operator*(const M4& b) const
    {
        PORT_TEMP0(M4, r);
        r.Mul(*this, b);
        return r;
    }
    void SetTranslate(const Vec3f& p)
    {
        float x = p.x, y = p.y, z = p.z;
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
    }
    void SetRotX(float a)
    {
        float s = sinf(a), c = cosf(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotY(float a)
    {
        float s = sinf(a), c = cosf(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s = sinf(a), c = cosf(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};

struct Node {
    char pad0[0x40];
    M4 mtx;             // 0x40
    char pad80[0x58];
    GP(M4) rest;        // 0xd8
};

// Script (object, node name, ang): rotate a node by `ang` about Z around its rest pose:
// M = T(-t) R^-1 Rz(ang) R T(t), where t and R are the rest translation and orientation.
extern "C" void Planetarium__RotateBoneVelTower(void* a, void* b) {
    char* obj = ts_PopActor(a, b, 0);
    PORT_TEMP0(S32, own);
    char* name = ts_PopString(a, b, &own);
    float ang = ts_PopFloat(a, b);
    Node* node = fn_8023B9F8(obj, name);
    PORT_TEMP0(Vec3f, e);
    PORT_TEMP0(M4, r);
    Vec3f t = node->rest->Pos();
    M4& m = node->mtx;
    m.SetTranslate(Neg(t));
    fn_8020EB48(node->rest, &e);
    r.SetRotY(-Y(e));
    m = m * r;
    r.SetRotX(-e.x);
    m = m * r;
    r.SetRotZ(-Z(e));
    m = m * r;
    r.SetRotZ(ang);
    m = m * r;
    r.SetRotZ(Z(e));
    m = m * r;
    r.SetRotX(e.x);
    m = m * r;
    r.SetRotY(Y(e));
    m = m * r;
    r.SetTranslate(t);
    m = m * r;
    Bone__MarkTransformDirty(node);
    if (own && name) operator delete[](name);
}
