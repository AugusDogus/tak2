#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0
// ppcdiff-run: PPC_RANDDATA=1 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0x91410000
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0x91410000
// ppcdiff-run: PPC_RANDDATA=1 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0x91410000
#include "math/vec.h"
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
    M33 operator*(float s) const
    {
        PORT_TEMP0(M33, r);
        r.m[0] = m[0] * s; r.m[1] = m[1] * s; r.m[2] = m[2] * s;
        r.m[3] = m[3] * s; r.m[4] = m[4] * s; r.m[5] = m[5] * s;
        r.m[6] = m[6] * s; r.m[7] = m[7] * s; r.m[8] = m[8] * s;
        return r;
    }
    M33 operator*(const M33& b) const
    {
        PORT_TEMP0(M33, r);
        r.m[0] = m[0] * b.m[0] + m[1] * b.m[3] + m[2] * b.m[6];
        r.m[1] = m[0] * b.m[1] + m[1] * b.m[4] + m[2] * b.m[7];
        r.m[2] = m[0] * b.m[2] + m[1] * b.m[5] + m[2] * b.m[8];
        r.m[3] = m[3] * b.m[0] + m[4] * b.m[3] + m[5] * b.m[6];
        r.m[4] = m[3] * b.m[1] + m[4] * b.m[4] + m[5] * b.m[7];
        r.m[5] = m[3] * b.m[2] + m[4] * b.m[5] + m[5] * b.m[8];
        r.m[6] = m[6] * b.m[0] + m[7] * b.m[3] + m[8] * b.m[6];
        r.m[7] = m[6] * b.m[1] + m[7] * b.m[4] + m[8] * b.m[7];
        r.m[8] = m[6] * b.m[2] + m[7] * b.m[5] + m[8] * b.m[8];
        return r;
    }
};
struct M4;
extern "C" M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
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
    M4 operator*(const M4& b) const
    {
        PORT_TEMP0(M4, r);
        r.Mul(*this, b);
        return r;
    }
    // inverse(*this) * a for a rigid *this
    M4 InverseMul(const M4& a) const
    {
        PORT_TEMP0(M4, t);
        float a00 = a.m[0][0];
        float a01 = a.m[0][1];
        float a02 = a.m[0][2];
        float a10 = a.m[1][0];
        float a11 = a.m[1][1];
        float a12 = a.m[1][2];
        float a20 = a.m[2][0];
        float a21 = a.m[2][1];
        float a22 = a.m[2][2];
        t.m[0][0] = m[0][0] * a00 + m[1][0] * a10 + m[2][0] * a20;
        t.m[0][1] = m[0][0] * a01 + m[1][0] * a11 + m[2][0] * a21;
        t.m[0][2] = m[0][0] * a02 + m[1][0] * a12 + m[2][0] * a22;
        t.m[0][3] = 0.0f;
        t.m[1][0] = m[0][1] * a00 + m[1][1] * a10 + m[2][1] * a20;
        t.m[1][1] = m[0][1] * a01 + m[1][1] * a11 + m[2][1] * a21;
        t.m[1][2] = m[0][1] * a02 + m[1][1] * a12 + m[2][1] * a22;
        t.m[1][3] = 0.0f;
        t.m[2][0] = m[0][2] * a00 + m[1][2] * a10 + m[2][2] * a20;
        t.m[2][1] = m[0][2] * a01 + m[1][2] * a11 + m[2][2] * a21;
        t.m[2][2] = m[0][2] * a02 + m[1][2] * a12 + m[2][2] * a22;
        t.m[2][3] = 0.0f;
        float d0 = m[3][0] * m[0][0] + m[3][1] * m[0][1] + m[3][2] * m[0][2];
        float d1 = m[3][0] * m[1][0] + m[3][1] * m[1][1] + m[3][2] * m[1][2];
        float d2 = m[3][0] * m[2][0] + m[3][1] * m[2][1] + m[3][2] * m[2][2];
        t.m[3][0] = a.m[3][0] - d0 * a00 - d1 * a10 - d2 * a20;
        t.m[3][1] = a.m[3][1] - d0 * a01 - d1 * a11 - d2 * a21;
        t.m[3][2] = a.m[3][2] - d0 * a02 - d1 * a12 - d2 * a22;
        t.m[3][3] = 1.0f;
        return t;
    }
    void Set(const M33& r)
    {
        m[0][0] = r.m[0]; m[0][1] = r.m[1]; m[0][2] = r.m[2]; m[0][3] = 0.0f;
        m[1][0] = r.m[3]; m[1][1] = r.m[4]; m[1][2] = r.m[5]; m[1][3] = 0.0f;
        m[2][0] = r.m[6]; m[2][1] = r.m[7]; m[2][2] = r.m[8]; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetPos(const Vec3f& p)
    {
        m[3][0] = p.x;
        m[3][1] = p.y;
        m[3][2] = p.z;
    }
};
// row vector times affine matrix
static inline Vec3f operator*(const Vec3f& v, const M4& M)
{
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
                 v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
                 v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
}
static inline Vec3f InvMul(const Vec3f& v, const M33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
struct Bone { M4 bind; };
struct Node { char p0[0xd8]; GP(Bone) bone; U8 scale; };
// One link of the chain: scene node, local rotation, position.
struct Link { GP(Node) node; M33 rot; Vec3f pos; };
struct Chain {
    GP(Chain) next;
    char p4[4];
    S32 count;            // 0x08
    GP(Link) links;       // 0x0c
    GP(M4) view;          // 0x10
    F32 margin;           // 0x14
    F32 scale;            // 0x18
};
extern "C" {
int fn_802AD408(Node*);
int fn_80240344(Chain* o, F32* scale, M4* S, M33* N, M4* Q);  // out a2=1 a3=16 a4=9 a5=16
void fn_80240DCC(Chain* o, int k, M33* N, M33* L);  // in a3=9 out a4=9
int fn_802AD814(Node*, M4*);
void fn_802AEC24(Node*, M4*);
}
// Poses the scene nodes of the chain from the simulated link positions, then does the same for the next chain.
extern "C" void fn_8023F858(Chain* o)
{
    if (!fn_802AD408(o->links[1].node)) return;
    PORT_TEMP0(M33, N);
    PORT_TEMP0(M4, S);
    PORT_TEMP0(M4, Q);
    if (!fn_80240344(o, &o->scale, &S, &N, &Q)) return;
    PORT_TEMP0(M33, L);
    fn_80240DCC(o, 1, &N, &L);
    PORT_TEMP0(M4, A);
    A.Set(L * o->scale);
    A.SetPos(o->links[0].pos * Q);
    A = o->links[1].node->bone->bind.InverseMul(A * S);
    fn_802AD814(o->links[1].node, &A);
    o->scale *= 0.03125f * (float)o->links[1].node->scale;
    float inv = 1.0f / o->scale;
    for (int i = 2; i < o->count; i++) {
        N = L * N;
        fn_80240DCC(o, i, &N, &L);
        A.Set(L);
        A.SetPos(InvMul((o->links[i - 1].pos - o->links[i - 2].pos) * inv, N));
        fn_802AEC24(o->links[i].node, &A);
    }
    if (o->next) fn_8023F858(o->next);
}
