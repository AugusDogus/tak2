#include "port/types.h"
struct M4;
extern "C" M4* Mtx44_Copy(M4*, const M4*);   // out-of-line copy of operator=
struct Vec3 {
    F32 x, y, z;
    Vec3() {}
    Vec3(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
};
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
    // *this = scale(v) * *this
    void PreScale(const Vec3& v)
    {
        PORT_TEMP0(M4, s);
        s.SetScale(v.x, v.y, v.z);
        Mul(s, *this);
    }
    void SetPos(const Vec3& p)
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
    void PreTranslate(const Vec3& v)
    {
        PORT_TEMP0(M4, s);
        s.SetTranslate(v.x, v.y, v.z);
        Mul(s, *this);
    }
    // *this = *this * translate(v)
    void PostTranslate(const Vec3& v)
    {
        PORT_TEMP0(M4, s);
        s.SetTranslate(v.x, v.y, v.z);
        Mul(*this, s);
    }
};
struct Quat {
    F32 x, y, z, w;
    void Set(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
};
struct Track { char pad[0x94]; Vec3 pivot; char pada0[0xca - 0xa0]; U8 euler, b0, b1, b2, t0, t1; };
struct Bone { char pad[0xd0]; GP(char) skel; char pad2[4]; GP(Track) info; };
extern "C" {
char* Skeleton__GetBoneById(char* skel, int idx);
void* fn_802AD9C0(char* o);
void fn_8020F814(void* anim, void* v);
void fn_8020F138(Quat* q);
void fn_8020FC30(Quat* a, void* b, float t, Quat* out);
void fn_8020F41C(Quat* a, Quat* b, Quat* out);
void fn_8020FA64(Quat* q, M4* m);
int Bone__SetTransformMatrix(Bone* o, M4* m);
}
extern "C" void fn_802ADD1C(Bone* o)
{
    Track* b = o->info;
    Quat tmp;
    F32 v[4];
    Quat q;
    PORT_TEMP0(M4, T);
    PORT_TEMP0(M4, M);
    fn_8020F814(fn_802AD9C0(Skeleton__GetBoneById(o->skel, b->t0)), v);
    if (b->euler) {
        float fx = (float)(int)b->b0, fy = (float)(int)b->b1, fz = (float)(int)b->b2;
        float x = v[0] * 0.01f, y = v[1] * 0.01f, z = v[2] * 0.01f;
        q.x = fx * x;
        q.y = fy * y;
        q.z = fz * z;
        q.w = 1.0f;
    } else if (b->b0) {
        fn_8020F138(&tmp);
        fn_8020FC30(&tmp, v, (float)(int)b->b0 * 0.01f, &q);
        if (b->b1 && b->t1) {
            Quat p = q;
            Quat r;
            fn_8020F814(fn_802AD9C0(Skeleton__GetBoneById(o->skel, b->t1)), v);
            fn_8020F138(&tmp);
            fn_8020FC30(&tmp, v, (float)(int)b->b1 * 0.01f, &r);
            fn_8020F41C(&p, &r, &q);
        }
    } else if (b->b2) {
        fn_8020F138(&q);
        float s = v[0] * 0.01f;
        q.x = (float)(int)b->b2 * s;
    }
    fn_8020FA64(&q, &M);
    const Vec3& c = b->pivot;
    T.SetTranslate(c.x, c.y, c.z);
    M.Mul(M, T);
    M.PreTranslate(-c);
    Bone__SetTransformMatrix(o, &M);
}
