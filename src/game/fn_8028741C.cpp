#include "math/vec.h"
struct M4;
extern "C" M4* Mtx44_Copy(M4*, const M4*);   // out-of-line copy of operator=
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
    void SetScale(float x, float y, float z)
    {
        m[0][0] = x; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = y; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = z; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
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
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
    // *this = scale(v) * *this
    void PreScale(const Vec3f& v)
    {
        PORT_TEMP0(M4, s);
        s.SetScale(v.x, v.y, v.z);
        Mul(s, *this);
    }
    void SetPos(const Vec3f& p)
    {
        m[3][0] = p.x;
        m[3][1] = p.y;
        m[3][2] = p.z;
    }
    void SetTranslate(float x, float y, float z)
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
    }
    // *this = translate(v) * *this
    void PreTranslate(const Vec3f& v)
    {
        PORT_TEMP0(M4, s);
        s.SetTranslate(v.x, v.y, v.z);
        Mul(s, *this);
    }
    // *this = *this * translate(v)
    void PostTranslate(const Vec3f& v)
    {
        PORT_TEMP0(M4, s);
        s.SetTranslate(v.x, v.y, v.z);
        Mul(*this, s);
    }
};
struct Model { char pad[0x10]; M4 m; };
struct Obj { char pad[0x80]; GP(Model) model; };
struct Node { M4 world; };
struct Voice {
    U32 id; char pad[4]; GP(Obj) obj; S32 xc; Vec3f pos; Vec3f local; char pad2[0xc]; GP(Node) node; U16 flags; char pad3[0x12]; GP(char) impl;
};
extern "C" {
extern GP(Voice) lbl_803D6200[];
void fn_80275DD0(void*);
void fn_80275DE0(void*);
int Emitter__Activate(void*);
int Emitter__Deactivate(void*);
void WindMgr__SetEnabledByHandle(void*, int);
}
extern "C" void fn_8028741C(unsigned id, int on)
{
    Voice* v = &lbl_803D6200[0][id >> 16];
    if (v->id != id) return;
    if (on == !(v->flags & 0x10)) return;
    if (on) v->flags &= ~0x10;
    else v->flags |= 0x10;
    switch (v->flags & 0xf) {
    case 1:
        if (on) fn_80275DD0(v->impl + 8);
        else fn_80275DE0(v->impl + 8);
        break;
    case 2:
        if (on) {
            PORT_TEMP0(M4, w);
            w.Mul(v->node->world, v->obj->model->m);
            v->pos = w.Transform(v->local);
            Emitter__Activate(v->impl);
        } else {
            Emitter__Deactivate(v->impl);
        }
        break;
    case 4:
        WindMgr__SetEnabledByHandle(v->impl, on);
        break;
    }
}
