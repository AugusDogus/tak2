#include "port/types.h"
// fn_8029618C: corners of a sprite quad from its size, its direction and the camera.
#include "math/vec.h"
struct M4;
struct Def { char pad[0x54]; U32 flags; };
struct Sprite {
    U32 id;
    U32 flags;
    S32 kind;
    GP(Def) def;
    Vec3f pos;
    Vec3f vel;
    char pad28[0x38 - 0x28];
    Vec3f rot;
    char pad44[0x64 - 0x44];
    Vec3f normal;
    char pad70[0x84 - 0x70];
    F32 f84;
    char pad88[0x94 - 0x88];
    Vec2f size;
};
extern "C" {
extern M4 lbl_803D5FF8;      // camera matrix
extern M4 lbl_803D5FB8;      // view matrix
extern Vec3f lbl_803D6148;   // offset
extern F32 lbl_80406F68;     // pi
float atan2f(float y, float x);   // atan2f
float sinf(float);    // sinf
float cosf(float);    // cosf
M4* Mtx44_Copy(M4*, const M4*);   // out-of-line copy of operator=
void Matrix__RotateVectors(M4* m, Vec3f* src, Vec3f* dst, int n);
int fn_8020EE2C(M4* m, Vec3f* v, int a, int b, int c);
Vec3f* fn_802926DC(Sprite*);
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
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotX(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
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
    void SetRotY(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    M4 operator*(const M4& b) const
    {
        PORT_TEMP0(M4, r);
        r.Mul(*this, b);
        return r;
    }
    // rotation by Euler angles: Z * (X * Y)
    void SetEuler(const Vec3f& a)
    {
        PORT_TEMP0(M4, tx);
        M4& x = tx;
        PORT_TEMP0(M4, y);
        PORT_TEMP0(M4, z);
        PORT_TEMP0(M4, t);
        x.SetRotX(a.x);
        y.SetRotY(a.y);
        z.SetRotZ(a.z);
        t.Mul(x, y);
        Mul(z, t);
    }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
// Returns the result by value as well; the unused copy is in the retail code.
static inline Vec3f RotateTo(Vec3f& d, const Vec3f& v, const M4& A)
{
    d.Set(v.x * A.m[0][0] + v.y * A.m[1][0] + v.z * A.m[2][0],
          v.x * A.m[0][1] + v.y * A.m[1][1] + v.z * A.m[2][1],
          v.x * A.m[0][2] + v.y * A.m[1][2] + v.z * A.m[2][2]);
    return d;
}
static inline void AddTo(Vec3f& a, const Vec3f& b) { a.x += b.x; a.y += b.y; a.z += b.z; }
static inline void SubFrom(Vec3f& a, const Vec3f& b) { a.x -= b.x; a.y -= b.y; a.z -= b.z; }
static inline float X(const Vec3f& s) { return s.x; }
static inline float Y(const Vec3f& s) { return s.y; }
static inline float Z(const Vec3f& s) { return s.z; }
static inline float LenXZ(const Vec3f& v) { return sqrtf(X(v) * X(v) + Z(v) * Z(v)); }
static inline float X(const Vec2f& s) { return s.x; }
static inline float Y(const Vec2f& s) { return s.y; }
static inline float Yaw(const Vec3f& v) { return Atan2(-Z(v), X(v)); }
static inline float Pitch(const Vec3f& v) { return Atan2(Y(v), LenXZ(v)); }

extern "C" void fn_8029618C(Sprite* o, Vec3f* centre, Vec3f* quad, Vec3f* aux, int opt)
{
    Vec3f src[2];
    Def* def = o->def;
    Vec3f dst[2];
    switch (def->flags & 0xc00000) {
    case 0:
    case 0xc00000: {
        src[0].Set(-X(o->size), Y(o->size), 0.0f);
        src[1].Set(X(o->size), Y(o->size), 0.0f);
        if (o->flags & 4) {
            PORT_TEMP(M4, m)(lbl_803D5FF8);
            Vec3f d;
            RotateTo(d, o->vel, lbl_803D5FB8);
            float a = Atan2(d.y, d.x);
            if (a != 0.0f) {
                PORT_TEMP0(M4, t);
                M4& r = t;
                r.SetRotZ(a);
                m.Mul(r, m);
            }
            Matrix__RotateVectors(&m, src, dst, 2);
        } else if (o->flags & 2) {
            PORT_TEMP(M4, m)(lbl_803D5FF8);
            float a = Z(o->rot);
            PORT_TEMP0(M4, t);
            M4& r = t;
            r.SetRotZ(a);
            m.Mul(r, m);
            Matrix__RotateVectors(&m, src, dst, 2);
        } else {
            Matrix__RotateVectors(&lbl_803D5FF8, src, dst, 2);
        }
        break;
    }
    case 0x400000: {
        PORT_TEMP0(M4, m);
        src[0].Set(-X(o->size), 0.0f, -Y(o->size));
        src[1].Set(X(o->size), 0.0f, -Y(o->size));
        if (o->flags & 4) {
            if (X(o->vel) == 0.0f && Y(o->vel) == 0.0f && Z(o->vel) == 0.0f) {
                m.SetIdentity();
            } else {
                m.SetRotY(Yaw(o->vel));
                {
                    float a = Pitch(o->vel);
                    PORT_TEMP0(M4, t);
                    M4& r = t;
                    r.SetRotZ(a);
                    m.Mul(r, m);
                }
                Vec3f d;
                RotateTo(d, o->vel, lbl_803D5FB8);
                if (!(d.z >= 0.0f)) d.z = -d.z;
                float a = Atan2(d.x, d.z);
                PORT_TEMP0(M4, t);
                M4& r = t;
                r.SetRotX(a);
                m.Mul(r, m);
            }
        } else if (o->flags & 0x100000) {
            fn_8020EE2C(&m, &o->normal, 1, 2, -1);
            if (o->flags & 2) {
                PORT_TEMP0(M4, e);
                e.SetEuler(o->rot);
                m = e * m;
            }
        } else if (o->flags & 2) {
            m.SetEuler(o->rot);
        } else {
            m.SetIdentity();
        }
        Matrix__RotateVectors(&m, src, dst, 2);
        if (opt & 0x800) *aux = m.Transform(lbl_803D6148);
        break;
    }
    case 0x800000: {
        PORT_TEMP0(M4, m);
        src[0].Set(-X(o->size), 0.0f, -Y(o->size));
        src[1].Set(X(o->size), 0.0f, -Y(o->size));
        if (o->flags & 4) {
            if (X(o->vel) == 0.0f && Y(o->vel) == 0.0f && Z(o->vel) == 0.0f) {
                m.SetRotY(o->rot.y);
            } else {
                o->rot.y = Yaw(o->vel);
                m.SetRotY(o->rot.y);
                float a = Pitch(o->vel);
                PORT_TEMP0(M4, t);
                M4& r = t;
                r.SetRotZ(a);
                m.Mul(r, m);
            }
        } else if (o->flags & 0x200002) {
            m.SetRotY(o->rot.y);
        } else {
            m.SetIdentity();
        }
        Matrix__RotateVectors(&m, src, dst, 2);
        if (opt & 0x800) *aux = m.Transform(lbl_803D6148);
        break;
    }
    }
    Vec3f* pos;
    if (o->f84 == 0.0f) pos = &o->pos;
    else pos = fn_802926DC(o);
    *centre = *pos;
    quad[0] = *pos;
    quad[1] = *pos;
    quad[2] = *pos;
    quad[3] = *pos;
    AddTo(quad[0], dst[0]);
    AddTo(quad[1], dst[1]);
    SubFrom(quad[2], dst[0]);
    SubFrom(quad[3], dst[1]);
}
