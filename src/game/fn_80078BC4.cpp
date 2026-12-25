#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
struct M4;
struct Part;
struct Bone;
extern "C" {
extern F32 lbl_803D5278[];               // frame time
extern F32 lbl_80406F88;                 // degrees -> radians
M4* fn_8000FBA0(M4*, const M4*);         // out-of-line copy of operator=
int fn_800843D8(Part*);
Bone* fn_802AD9D8(char*, int);
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
void fn_802AD2A8(Bone*);
}
// Copies s to d and returns the copy by value (the unused result stays on the stack).
static inline Vec3f SetV(Vec3f& d, const Vec3f& s) { d.Set(s.x, s.y, s.z); return d; }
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
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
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
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
};
struct Spin { char p0[0x30]; Vec3f rate; };
struct Kind { char p0[0x58]; GFN(void, think, (Part*, void*)); char p5c[4]; U32 flags; GP(Spin) spin; };
struct Bone { char p0[0x40]; M4 m; };
struct Model { char p0[0xc]; GP(char) skel; };
struct Part {
    char p0[0x80];
    GP(Model) model;            // 0x80
    char p84[0x368 - 0x84];
    S32 h368;                   // 0x368
    GP(Kind) kind;              // 0x36c
    char p370[0x42c - 0x370];
    S32 f42c;
    char p430[0x45c - 0x430];
    S32 off;                    // 0x45c
    char p460[0x468 - 0x460];
    U8 bone;                    // 0x468
    char p469[3];
    Vec3f ang;                  // 0x46c
};

// Spinning part: run the base update and the per-frame callback (+0x36c type +0x58), then, if the
// type spins (flag 0x2000), advance the angles (+0x46c) by the type's rate (+0x64 -> +0x30) times
// the frame time and set the part's bone matrix (+0x468 bone index) to Rx * Ry * Rz.
extern "C" void fn_80078BC4(Part* o)
{
    fn_800843D8(o);
    o->f42c = 0;
    if (o->kind->think && !o->off) o->kind->think(o, &o->h368);
    if (o->kind->flags & 0x2000) {
        Bone* bone = fn_802AD9D8(o->model->skel, o->bone);
        Vec3f rate;
        SetV(rate, o->kind->spin->rate);
        o->ang = o->ang + rate * lbl_803D5278[0];
        const Vec3f& ang = o->ang;
        M4& dst = bone->m;
        M4 rx, ry, rz;
        M4& x = rx;
        x.SetRotX(ang.x * lbl_80406F88);
        ry.SetRotY(ang.y * lbl_80406F88);
        rz.SetRotZ(ang.z * lbl_80406F88);
        PORT_TEMP0(M4, xy);
        xy.Mul(x, ry);
        dst.Mul(rz, xy);
        fn_802AD2A8(bone);
    }
}
