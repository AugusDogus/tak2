#include "port/types.h"
// ppcdiff-plain: off random pointers are unaligned so overlapping partial-word stores differ in order; steered runs use aligned chains
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_80240344=1,fn_802AE24C=0x91409000 PPC_POKE=a1+8=4,a1+0xc=0x91400000,0x91400000=0x91401000,0x914010d8=0x91402000,0x91400034=0x91403000,0x914030d8=0x91404000,a1+0x10=0x91405000,0x91400068=0x91406000,0x9140009c=0x91407000,0x914060d8=0x91408000,0x914070d8=0x91408000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_80240344=1,fn_802AE24C=0x91409000 PPC_POKE=a1+8=4,a1+0xc=0x91400000,0x91400000=0x91401000,0x914010d8=0x91402000,0x91400034=0x91403000,0x914030d8=0x91404000,a1+0x10=0x91405000,0x91400068=0x91406000,0x9140009c=0x91407000,0x914060d8=0x91408000,0x914070d8=0x91408000
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_80240344=1,fn_802AE24C=0x91409000 PPC_POKE=a1+8=4,a1+0xc=0x91400000,0x91400000=0x91401000,0x914010d8=0x91402000,0x91400034=0x91403000,0x914030d8=0x91404000,a1+0x10=0x91405000,0x91400068=0x91406000,0x9140009c=0x91407000,0x914060d8=0x91408000,0x914070d8=0x91408000
// ppcdiff-run: PPC_RANDDATA=1 PPC_RET=fn_80240344=1,fn_802AE24C=0x91409000 PPC_POKE=a1+8=4,a1+0xc=0x91400000,0x91400000=0x91401000,0x914010d8=0x91402000,0x91400034=0x91403000,0x914030d8=0x91404000,a1+0x10=0x91405000,0x91400068=0x91406000,0x9140009c=0x91407000,0x914060d8=0x91408000,0x914070d8=0x91408000
#include "math/vec.h"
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
        fn_8000FBA0(this, &t);
    }
    M4 operator*(const M4& b) const
    {
        PORT_TEMP0(M4, r);
        r.Mul(*this, b);
        return r;
    }
    // *this = a * inverse(p) for a rigid p
    void MulInverse(const M4& a, const M4& p)
    {
        PORT_TEMP0(M4, r);
        r.m[0][0] = a.m[0][0] * p.m[0][0] + a.m[0][1] * p.m[0][1] + a.m[0][2] * p.m[0][2];
        r.m[0][1] = a.m[0][0] * p.m[1][0] + a.m[0][1] * p.m[1][1] + a.m[0][2] * p.m[1][2];
        r.m[0][2] = a.m[0][0] * p.m[2][0] + a.m[0][1] * p.m[2][1] + a.m[0][2] * p.m[2][2];
        r.m[0][3] = 0.0f;
        r.m[1][0] = a.m[1][0] * p.m[0][0] + a.m[1][1] * p.m[0][1] + a.m[1][2] * p.m[0][2];
        r.m[1][1] = a.m[1][0] * p.m[1][0] + a.m[1][1] * p.m[1][1] + a.m[1][2] * p.m[1][2];
        r.m[1][2] = a.m[1][0] * p.m[2][0] + a.m[1][1] * p.m[2][1] + a.m[1][2] * p.m[2][2];
        r.m[1][3] = 0.0f;
        r.m[2][0] = a.m[2][0] * p.m[0][0] + a.m[2][1] * p.m[0][1] + a.m[2][2] * p.m[0][2];
        r.m[2][1] = a.m[2][0] * p.m[1][0] + a.m[2][1] * p.m[1][1] + a.m[2][2] * p.m[1][2];
        r.m[2][2] = a.m[2][0] * p.m[2][0] + a.m[2][1] * p.m[2][1] + a.m[2][2] * p.m[2][2];
        r.m[2][3] = 0.0f;
        float x = a.m[3][0] - p.m[3][0];
        float y = a.m[3][1] - p.m[3][1];
        float z = a.m[3][2] - p.m[3][2];
        r.m[3][0] = x * p.m[0][0] + y * p.m[0][1] + z * p.m[0][2];
        r.m[3][1] = x * p.m[1][0] + y * p.m[1][1] + z * p.m[1][2];
        r.m[3][2] = x * p.m[2][0] + y * p.m[2][1] + z * p.m[2][2];
        r.m[3][3] = 1.0f;
        *this = r;
    }
};
// row vector times affine matrix
static inline Vec3f operator*(const Vec3f& v, const M4& M)
{
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
                 v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
                 v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
}
static inline float Min(float a, float b) { if (!(b >= a)) return b; return a; }
static inline float Max(float a, float b) { if (!(b <= a)) return b; return a; }
static inline Vec3f Min(const Vec3f& a, const Vec3f& b) { return Vec3f(Min(a.x, b.x), Min(a.y, b.y), Min(a.z, b.z)); }
static inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
struct Bone { M4 bind; char pad40[0x54]; Vec3f start; Vec3f end; };
struct Node { char p0[0xd8]; GP(Bone) bone; U8 scale; };
// One link of the chain: scene node, local rotation, position.
struct Link { GP(Node) node; Mtx33 rot; Vec3f pos; };
struct Chain {
    char p0[8];
    S32 count;            // 0x08
    GP(Link) links;       // 0x0c
    GP(M4) view;          // 0x10
    F32 margin;           // 0x14
    F32 scale;            // 0x18
    Vec3f lo;             // 0x1c
    Vec3f hi;             // 0x28
    void Grow(const Vec3f& c) { lo = Min(lo, c); hi = Max(hi, c); }
};
extern "C" {
int fn_80240344(Chain* o, F32* scale, M4* S, Mtx33* N, M4* Q);  // out a3=16 out a4=9 out a5=16
int fn_802AD814(Node*, M4*);
const M4* fn_802AE24C(Node*);
void fn_802AD470(Node*, float);
void fn_802AD8FC(Node*);
}
// Places the first link of the chain, then lays the links out in their rest pose and refreshes the bounds.
extern "C" void fn_8023ED30(Chain* o)
{
    PORT_TEMP0(Mtx33, N);
    PORT_TEMP0(M4, S);
    PORT_TEMP0(M4, Q);
    if (!fn_80240344(o, &o->scale, &S, &N, &Q)) return;
    PORT_TEMP0(M4, A);
    A.SetScale(o->scale, o->scale, o->scale);
    A.MulInverse(A, o->links[0].node->bone->bind);
    A.Mul(A, S);
    fn_802AD814(o->links[1].node, &A);
    PORT_TEMP0(M4, M);
    M = *fn_802AE24C(o->links[1].node) * *o->view;
    o->scale *= 0.03125f * (float)o->links[1].node->scale;
    o->links[0].pos = o->links[1].node->bone->start * M;
    o->lo = o->links[0].pos;
    o->hi = o->links[0].pos;
    o->links[1].pos = o->links[1].node->bone->end * M;
    o->Grow(o->links[1].pos);
    for (int i = 2; i < o->count; i++) {
        fn_802AD470(o->links[i].node, 1.0f);
        fn_802AD8FC(o->links[i].node);
        o->links[i].pos = o->links[i].node->bone->end * M;
        o->Grow(o->links[i].pos);
    }
}
