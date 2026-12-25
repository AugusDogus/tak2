#include "port/types.h"
#include "math/vec.h"
struct M4;
extern "C" {
extern F32 lbl_80406F68;     // pi
extern F32 lbl_80406F70;     // pi / 2
extern Vec3f lbl_803DA624[];          // unit circle, 12 points
float sinf(float);            // sinf
float cosf(float);            // cosf
int Mtx44_Copy(M4*, const M4*);     // out-of-line copy of operator=
void Matrix__TransformPoints(M4* m, Vec3f* in, Vec3f* out, int n);
void DebugDraw__QueueLine(Vec3f* a, Vec3f* b, void* col);
void fn_802B58C4(Vec3f* o, float s, void* col);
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
        Mtx44_Copy(this, &t);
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
        float s = sinf(a);
        float c = cosf(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetScale(float x, float y, float z)
    {
        m[0][0] = x; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = y; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = z; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = *this * scale(k)
    void PostScale(float k)
    {
        PORT_TEMP0(M4, s);
        s.SetScale(k, k, k);
        Mul(*this, s);
    }
    void SetRow(int i, const Vec3f& v)
    {
        m[i][0] = v.x;
        m[i][1] = v.y;
        m[i][2] = v.z;
    }
    M4 operator*(const M4& b) const
    {
        PORT_TEMP0(M4, r);
        r.Mul(*this, b);
        return r;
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
};
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
// Debug draw: wireframe capsule from a to b with radius r (six longitudinal rings split at the equator, two end circles).
extern "C" void fn_802B5C64(Vec3f* a, Vec3f* b, float r, void* col)
{
    PORT_TEMP(Vec3f, mid)((*a + *b) * 0.5f);
    Vec3f dir = *b - *a;
    if (!Normalize(dir)) {
        fn_802B58C4(&mid, r, col);
        return;
    }
    Vec3f side;
    Vec3f d = Abs(dir);
    if (!(d.x >= d.y)) {
        if (!(d.x >= d.z))
            side.Set(0.0f, dir.z, -dir.y);
        else
            side.Set(dir.y, -dir.x, 0.0f);
    } else {
        if (!(d.y >= d.z))
            side.Set(-dir.z, 0.0f, dir.x);
        else
            side.Set(dir.y, -dir.x, 0.0f);
    }
    NormFast(side);
    M4 frame;
    frame.SetTranslate(mid);
    frame.SetRow(0, side);
    frame.SetRow(1, dir);
    frame.SetRow(2, Cross(side, dir));
    PORT_TEMP0(M4, ring);
#ifdef TAK2_HOST
    Vec3f* pts = (Vec3f*)port_temp(sizeof(Vec3f) * 12);
#else
    Vec3f pts[12];
#endif
    Vec3f half = *b - mid;
    Vec3f full = half * 2.0f;
    PORT_TEMP0(Vec3f, last);
    unsigned j;
    for (int i = 0; i <= 5; i++) {
        ring.SetRotY(lbl_80406F68 * (float)i / 6.0f);
        ring.PostScale(r);
        ring = ring * frame;
        Matrix__TransformPoints(&ring, lbl_803DA624, pts, 12);
        pts[0] += half;
        for (j = 0; j <= 5; j++) {
            pts[j + 1] += half;
            DebugDraw__QueueLine(&pts[j], &pts[j + 1], col);
        }
        last = pts[6];
        pts[6] -= full;
        DebugDraw__QueueLine(&last, &pts[6], col);
        for (j = 6; j <= 10; j++) {
            pts[j + 1] -= half;
            DebugDraw__QueueLine(&pts[j], &pts[j + 1], col);
        }
        last = pts[0] - full;
        DebugDraw__QueueLine(&pts[j], &last, col);
        DebugDraw__QueueLine(&last, &pts[0], col);
    }
    ring.SetRotX(lbl_80406F70);
    ring.PostScale(r);
    ring = ring * frame;
    Matrix__TransformPoints(&ring, lbl_803DA624, pts, 12);
    pts[0] += half;
    for (j = 0; j <= 10; j++) {
        pts[j + 1] += half;
        DebugDraw__QueueLine(&pts[j], &pts[j + 1], col);
    }
    DebugDraw__QueueLine(&pts[j], &pts[0], col);
    pts[0] -= full;
    for (j = 0; j <= 10; j++) {
        pts[j + 1] -= full;
        DebugDraw__QueueLine(&pts[j], &pts[j + 1], col);
    }
    DebugDraw__QueueLine(&pts[j], &pts[0], col);
}
