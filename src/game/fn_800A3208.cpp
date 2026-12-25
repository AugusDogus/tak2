// ppcdiff-plain: off the segment count is random and loops to the step limit; every run pins it
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_AFTER=fn_801C9980:a2+0=0x3f800000;fn_801C9980:a2+4=0x40000000;fn_801C9980:a2+8=0x3f800000 PPC_POKE=a1+0x440=2,a1+0x590=3,a1+0x448=0x3f800000,a1+0x44c=0x3f800000,a1+0x450=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_AFTER=fn_801C9980:a2+0=0x3f800000;fn_801C9980:a2+4=0x40000000;fn_801C9980:a2+8=0x3f800000 PPC_POKE=a1+0x440=2,a1+0x590=3,a1+0x448=0x3f800000,a1+0x44c=0x40400000,a1+0x450=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_AFTER=fn_801C9980:a2+0=0x3f800000;fn_801C9980:a2+4=0x40000000;fn_801C9980:a2+8=0x3f800000 PPC_POKE=a1+0x440=2,a1+0x590=3,a1+0x448=0x3f800000,a1+0x44c=0x40000000,a1+0x450=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_POKE=a1+0x440=2,a1+0x590=3
// ppcdiff-run: PPC_FEWVALS=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x440=2,a1+0x590=3
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_POKE=a1+0x440=2,a1+0x590=3
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_POKE=a1+0x440=1,a1+0x590=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x440=3,a1+0x590=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_POKE=a1+0x440=0,a1+0x590=5
#include "port/types.h"
#include "math/vec.h"
struct M4;
extern "C" {
M4* fn_8000FBA0(M4*, const M4*);         // out-of-line copy of operator=
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
extern const F32 lbl_80406F68;           // pi
float fn_8018C24C(float y, float x);     // atan2
extern F32 lbl_803C6E88[][20];           // arc-length tables of the two curves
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
    M4& Ref() { return *this; }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = *this * rotation about Y
    void RotateY(float a)
    {
        PORT_TEMP0(M4, r);
        r.Ref().SetRotY(a);
        Mul(*this, r);
    }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
struct Curve { Vec3f p[4]; };
// One end of a sprung bridge. Every F32 pair holds the values of the two sides.
struct Joint {
    Curve curve;
    F32 swingRest[2], twistRest[2];
    F32 swing[2], swingVel[2], twist[2], twistVel[2];
    F32 swingGoal[2], twistGoal[2];
    F32 oldSwing[2], oldSwingVel[2], oldTwist[2], oldTwistVel[2];
};
struct Config {
    char p0[4];
    U8 part[16];               // model part of each segment, 0xff: none
    M4 mtx[15];                // rest pose of each segment
    Vec3f center[15];
    Vec3f rail[2][16];
};
struct Ends { Vec3f v[2]; };             // one point on each curve
struct Knot { char p0[0x28]; Vec3f pos; };
struct Rope { char p0[0xc]; GP(Knot) knots; Knot& At(int i) { return knots[i]; } };
struct Inst { char p0[0x10]; M4 mtx; };
struct Dangle {
    char p0[0x80];
    GP(Inst) inst;
    char p84[0x440 - 0x84];
    S32 segments;
    F32 length;
    Joint joints[2];
    char p568[0x57c - 0x568];
    GP(Config) cfg;
    char p580[0x588 - 0x580];
    GP(Rope) ropes[2];
    S32 rails;
};
extern "C" {
void fn_801C9980(Curve*, Vec3f* pos, Vec3f* dir, float t);
void fn_800A4158(Dangle*, Curve*, int row, int n);
char* fn_8023B9D0(Dangle*, int part);
void fn_802AEC24(char*, const M4*);
void fn_8023F858(Rope*);
void fn_800A3A40(Dangle*);
}
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline float LenXZ(const Vec3f& v) { return fn_8018CF54(v.x * v.x + v.z * v.z); }
// Lays the bridge along its two curves: each segment's part gets a matrix from the middle of the segment, its pitch
// and its roll (height difference of the curves), and the two ropes' knots follow the segment ends.
extern "C" void fn_800A3208(Dangle* p)
{
    fn_800A4158(p, &p->joints[0].curve, 0, p->segments);
    fn_800A4158(p, &p->joints[1].curve, 1, p->segments);
    Vec3f cur[2];
    cur[0] = p->joints[0].curve.p[0];
    cur[1] = p->joints[1].curve.p[0];
    for (int i = 0; i < p->segments; i++) {
        PORT_TEMP0(Ends, next);
        fn_801C9980(&p->joints[0].curve, &next.v[0], 0, lbl_803C6E88[0][i + 1]);
        fn_801C9980(&p->joints[1].curve, &next.v[1], 0, lbl_803C6E88[1][i + 1]);
        if (p->cfg->part[i] != 0xff) {
            Vec3f mid = (next.v[0] + cur[0]) * 0.5f;
            float rise = (next.v[1].y + cur[1].y) * 0.5f - mid.y;
            mid.y -= Y(p->cfg->center[i]);
            mid.z -= Z(p->cfg->center[i]);
            Vec3f d = next.v[0] - cur[0];
            float pitch = Atan2(-d.y, LenXZ(d));
            float roll = Atan2(rise, 2.5f);
            PORT_TEMP0(M4, m);
            m.SetRotZ(pitch);
            m.RotateY(roll);
            m.m[3][0] = mid.y;
            m.m[3][1] = mid.z;
            m.m[3][2] = mid.x;
            PORT_TEMP0(M4, w);
            w.Mul(m, p->cfg->mtx[i]);
            fn_802AEC24(fn_8023B9D0(p, p->cfg->part[i]), &w);
            if (i < p->rails) {
                for (int j = 0; j < 2; j++) {
                    Rope* r = p->ropes[j];
                    if (r) {
                        Vec3f v = cur[j] + p->cfg->rail[j][i];
                        r->At(i).pos = p->inst->mtx.Transform(v);
                    }
                }
            }
        }
        cur[0] = next.v[0];
        cur[1] = next.v[1];
    }
    for (int j = 0; j < 2; j++) {
        if (p->ropes[j]) {
            if (p->rails > p->segments) {
                Vec3f v = cur[j] + p->cfg->rail[j][p->segments];
                p->ropes[j]->At(p->segments).pos = p->inst->mtx.Transform(v);
            }
            fn_8023F858(p->ropes[j]);
        }
    }
    fn_800A3A40(p);
}
