// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0,0x92610000=0,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=0,0x9261003c=0x92640000,0x92620008=0,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0,0x92610000=0,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=0,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0x92620000,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0,0x92600000=0,0x92610000=0,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0x92620000,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=0,0x9262003c=0x92641000,a1+0x434=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=0,0x9261003c=0x92640000,0x92620008=0,0x9262003c=0x92641000,a1+0x434=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0x92620000,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=0,0x9261003c=0x92640000,0x92620008=0,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0,0x92600000=0x92610000,0x92610000=0x92620000,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0x92620000,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=0,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0x92620000,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0x92620000,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=0,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0,0x92600000=0x92610000,0x92610000=0,0x9261017c=0x92620000,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=0,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0x92620000,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=0,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
struct M4;
// Bit-flag value type (user copy constructor: results go through stack temporaries).
struct Flags {
    U32 v;
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    Flags operator&(const Flags& o) const { Flags r(*this); r.v &= o.v; return r; }
};
struct Obj;
struct Chain;
struct Part;
struct M44;
struct M33;
extern "C" {
extern char lbl_803D55F4[];          // level stream
extern char lbl_803D53E4[];          // resource manager
extern U32 lbl_80405C00;
extern Flags lbl_80405BF0, lbl_80405BE4, lbl_80405BCC;
extern U32 lbl_80407054;             // link flag: pinned
char* fn_801E1F28(char*);
int fn_801CBA50(char*, const char*, int, int);
int fn_80202138(Obj*);
int fn_80207D58(Obj*, const char*, int);
int fn_802AF10C(void* tbl, GP(Part)* out, const char* name);   // out a2=1
void fn_8020F088(M44* src, M33* rot, Vec3f* pos, F32* sx, F32* sy, F32* sz, F32* a, F32* b, F32* c);  // in a1=16f out a2=9 a3=3 a4=1 a5=1 a6=1 a7=1 a8=1 a9=1
void fn_8009DB28(M33*, Vec3f* mn, Vec3f* mx, float, float, float);   // in a1=9 a2=3 a3=3 out a2=3 a3=3
void fn_8020B34C(Obj*);
void fn_80252418(Obj*);
int fn_8024FA6C(Chain*, int, M4*);   // in a3=16f
M4* fn_8000FBA0(M4*, const M4*);     // out-of-line copy of operator=; out a1=16 in a2=16f
float fn_8018D424(float);            // sinf
float fn_8018D25C(float);            // cosf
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
    void SetRotX(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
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
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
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
    void SetPos(const Vec3f& p) { m[3][0] = p.x; m[3][1] = p.y; m[3][2] = p.z; }
};
struct M44 { F32 m[4][4]; };
// a * b for affine matrices
static inline M44 operator*(const M44& a, const M44& b)
{
    M44 r;
    r.m[0][0] = a.m[0][0] * b.m[0][0] + a.m[0][1] * b.m[1][0] + a.m[0][2] * b.m[2][0];
    r.m[0][1] = a.m[0][0] * b.m[0][1] + a.m[0][1] * b.m[1][1] + a.m[0][2] * b.m[2][1];
    r.m[0][2] = a.m[0][0] * b.m[0][2] + a.m[0][1] * b.m[1][2] + a.m[0][2] * b.m[2][2];
    r.m[0][3] = 0.0f;
    r.m[1][0] = a.m[1][0] * b.m[0][0] + a.m[1][1] * b.m[1][0] + a.m[1][2] * b.m[2][0];
    r.m[1][1] = a.m[1][0] * b.m[0][1] + a.m[1][1] * b.m[1][1] + a.m[1][2] * b.m[2][1];
    r.m[1][2] = a.m[1][0] * b.m[0][2] + a.m[1][1] * b.m[1][2] + a.m[1][2] * b.m[2][2];
    r.m[1][3] = 0.0f;
    r.m[2][0] = a.m[2][0] * b.m[0][0] + a.m[2][1] * b.m[1][0] + a.m[2][2] * b.m[2][0];
    r.m[2][1] = a.m[2][0] * b.m[0][1] + a.m[2][1] * b.m[1][1] + a.m[2][2] * b.m[2][1];
    r.m[2][2] = a.m[2][0] * b.m[0][2] + a.m[2][1] * b.m[1][2] + a.m[2][2] * b.m[2][2];
    r.m[2][3] = 0.0f;
    r.m[3][0] = a.m[3][0] * b.m[0][0] + a.m[3][1] * b.m[1][0] + a.m[3][2] * b.m[2][0] + b.m[3][0];
    r.m[3][1] = a.m[3][0] * b.m[0][1] + a.m[3][1] * b.m[1][1] + a.m[3][2] * b.m[2][1] + b.m[3][1];
    r.m[3][2] = a.m[3][0] * b.m[0][2] + a.m[3][1] * b.m[1][2] + a.m[3][2] * b.m[2][2] + b.m[3][2];
    r.m[3][3] = 1.0f;
    return r;
}
struct M33 : Mtx33 {
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    void Set(float a, float b, float c, float d, float e, float f, float g, float h, float i)
    {
        m[0] = a; m[1] = b; m[2] = c;
        m[3] = d; m[4] = e; m[5] = f;
        m[6] = g; m[7] = h; m[8] = i;
    }
};
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
struct Aabb {
    Vec3f lo, hi;
    // Inferred: the caller below passes 0, so nothing of the body is left, but retail has the block boundary here.
    void Grow(float r)
    {
        if (r != 0.0f) {
            lo.x -= r; lo.y -= r; lo.z -= r;
            hi.x += r; hi.y += r; hi.z += r;
        }
    }
};
// Collision box of the object, with the frame it follows.
struct Box {
    S32 kind;
    Aabb b;
    F32 radius;
    GP(M33) rot;
    GP(Vec3f) pos;
    void SetFrame(M33* r, Vec3f* p) { rot = r; pos = p; }
    void SetRadius() { radius = b.hi.Length(); }
};
struct Geom { M44 m; char p40[0xd0 - 0x40]; Vec3f lo, hi; };
struct Part { char p0[0xd8]; GP(Geom) geom; };
struct Inst { char p0[0xc]; GP(void) parts; M44 m; };
// One segment of a simulated chain; settings for one link are written through range-checked setters.
struct ChainNode { S32 part; char p4[0x34 - 4]; };
struct ChainBody { S32 f0; U32 flags; char p8[0x54 - 8]; F32 invMass; char p58[0x6c - 0x58]; };
struct Chain {
    GP(Chain) child;
    char p4[4];
    S32 count;
    GP(ChainNode) nodes;
    char p10[0x3c - 0x10];
    GP(ChainBody) bodies;
    char p40[8];
    Vec3f gravity;
    char p54[0x17c - 0x54];
    GP(Chain) next;
    Chain* Next() { if (child) return child; return next; }
    void SetMass(int i, float m)
    {
        if (i >= 0 && i < count) {
            if (!IsZero(m, 1.0f)) bodies[i].invMass = 1.0f / m;
        }
    }
    void SetFlags(int i, U32 f) { if (i >= 0 && i < count) bodies[i].flags = f; }
};
struct ChainModel { GP(Chain) root; };
struct ChainDef {
    char p0[0x90];
    Vec3f pos; char p9c[0xa8 - 0x9c];
    Vec3f rot;
};
struct Obj {
    char p0[0x10];
    U32 f10;
    char p14[0x34 - 0x14];
    Vec3f pos;
    char p40[0x80 - 0x40];
    GP(Inst) inst;
    char p84[0xa0 - 0x84];
    GP(ChainModel) chain;
    char pa4[0x138 - 0xa4];
    Box box;
    char p160[0x27c - 0x160];
    Vec3f world;
    char p288[0x37c - 0x288];
    Flags f37c;
    char p380[0x404 - 0x380];
    S32 templ;
    char p408[4];
    GP(ChainDef) def;
    M33 rot;
    S32 part;
    S32 f438;
    F32 f43c;
    S32 f440;
    F32 f444;
    S32 f448;
    F32 f44c;
    S32 f450, f454, f458;
    void SetKind(Flags k) { f37c = k & (lbl_80405BF0 | lbl_80405BE4); }
};

// Breakable trunk or log set-up: material, box from the "Trunk" part of the model (or a default box), collision
// body, and the attached chains, placed with the angles and position of the definition and given gravity.
extern "C" int fn_8009C65C(Obj* o)
{
    o->f444 = 0.0f;
    o->f43c = 1.0f;
    o->templ = fn_801CBA50(lbl_803D53E4, fn_801E1F28(lbl_803D55F4), 0, 0);
    if (!fn_80202138(o)) return 0;
    o->f10 |= lbl_80405C00;
    fn_80207D58(o, "wood", 0);
    PORT_TEMP0(GP(Part), part);
    if (fn_802AF10C(o->inst->parts, &part, "Trunk")) {
        PORT_TEMP0(F32, sx);
        PORT_TEMP0(F32, sy);
        PORT_TEMP0(F32, sz);
        PORT_TEMP0(F32, a);
        PORT_TEMP0(F32, b);
        PORT_TEMP0(F32, c);
        PORT_TEMP(M44, w)(part->geom->m * o->inst->m);
        fn_8020F088(&w, &o->rot, &o->world, &sx, &sy, &sz, &a, &b, &c);
        PORT_TEMP0(M33, s);
        s.Set(sx, 0.0f, 0.0f, sy * a, sy, 0.0f, sz * b, sz * c, sz);
        Vec3f lo = part->geom->lo;
        Vec3f hi = part->geom->hi;
        PORT_TEMP(Vec3f, mn)(lo * s);
        PORT_TEMP(Vec3f, mx)(mn);
        fn_8009DB28(&s, &mn, &mx, hi.x, lo.y, lo.z);
        fn_8009DB28(&s, &mn, &mx, lo.x, hi.y, lo.z);
        fn_8009DB28(&s, &mn, &mx, hi.x, hi.y, lo.z);
        fn_8009DB28(&s, &mn, &mx, lo.x, lo.y, hi.z);
        fn_8009DB28(&s, &mn, &mx, hi.x, lo.y, hi.z);
        fn_8009DB28(&s, &mn, &mx, lo.x, hi.y, hi.z);
        fn_8009DB28(&s, &mn, &mx, hi.x, hi.y, hi.z);
        Vec3f center = (mn + mx) * 0.5f;
        Aabb& bb = o->box.b;
        bb.hi = mx - center;
        bb.lo = Neg(bb.hi);
        bb.Grow(0.0f);
        o->world += center * o->rot;
        o->SetKind(lbl_80405BCC);
        fn_8020B34C(o);
        o->part = (S32)PORT_ADDR(part);
        o->f450 = 1;
    } else {
        o->part = 0;
        o->SetKind(lbl_80405BE4);
        fn_8020B34C(o);
        o->world = o->pos;
        o->rot.SetIdentity();
        o->box.b.hi.Set(0.2f, 1.0f, 0.2f);
        o->box.b.lo = Neg(o->box.b.hi);
        o->f450 = 0;
        fn_80252418(o);
    }
    o->box.SetRadius();
    o->box.SetFrame(&o->rot, &o->world);
    if (o->chain) {
        Chain* n = o->chain->root;
        if (!o->part) o->part = n->nodes[0].part;
        for (; n; n = n->Next()) {
            PORT_TEMP0(M4, m);
            m.SetEuler(o->def->rot);
            m.SetPos(o->def->pos);
            fn_8024FA6C(n, o->part, &m);
            n->gravity.Set(0.0f, -9.81f, 0.0f);
            n->SetMass(0, 1.0f);
            n->SetFlags(0, lbl_80407054);
        }
    }
    o->f438 = 0;
    o->f440 = 0;
    o->f448 = 0;
    o->f44c = 0.0f;
    o->f454 = 0;
    o->f458 = 1;
    return 1;
}
