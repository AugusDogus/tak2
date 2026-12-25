#include "port/types.h"
#include "math/vec.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_VRET=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_8000FBA0=1 PPC_FEWVALS=2
struct M4;
extern "C" M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
struct Quat { F32 x, y, z, w; };
static inline float Len(const Vec3f& v) { return fn_8018CF54((v * v).Ref().Ref().Sum()); }
struct Pose { Quat rot; Vec3f pos; };
struct M4 {
    F32 m[4][4];
    M4() {}
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    bool IsIdentity() const
    {
        return m[0][0] == 1.0f && m[0][1] == 0.0f && m[0][2] == 0.0f && m[0][3] == 0.0f
            && m[1][0] == 0.0f && m[1][1] == 1.0f && m[1][2] == 0.0f && m[1][3] == 0.0f
            && m[2][0] == 0.0f && m[2][1] == 0.0f && m[2][2] == 1.0f && m[2][3] == 0.0f
            && m[3][0] == 0.0f && m[3][1] == 0.0f && m[3][2] == 0.0f && m[3][3] == 1.0f;
    }
    void GetRow(int i, Vec3f& v) const { v.x = m[i][0]; v.y = m[i][1]; v.z = m[i][2]; }
    Vec3f Row(int i) const { return Vec3f(m[i][0], m[i][1], m[i][2]); }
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
};
struct Track;
struct Node {
    M4 world; M4 local; char a[0xc4 - 0x80]; GP(Node) next; char b[0xd4 - 0xc8]; GP(Track) track; char c[4];
    union { U32 flags; U8 bytes[4]; };
};
struct Channel { U32 key; GP(Node) first; };
struct Inst { char a[0x14]; GP(Channel) channels; };
extern "C" {
void fn_802B0424(char*, Inst*, int, unsigned);
void fn_802AE4D8(Node*, M4*);               // out a2=16
void fn_802B0C60(M4*, Pose*);                   // matrix -> quaternion + translation  in a1=16 out a2=7
void fn_8020F514(Quat* a, Quat* b, float t, Quat* out);   // in a1=4 in a2=4 out a3=4
void fn_8020FC30(Quat* a, Quat* b, float t, Quat* out);   // quaternion blend in a1=4,a2=3 out a3=4
void fn_8020FA64(Quat* q, M4* m);                   // quaternion -> 4x4 matrix in a1=4 out a2=16
int fn_802AD030(Track*, Node*, M4* m, int i, int bit, Vec3f* scale);   // out a3=16 out a6=3
void fn_802AD2A8(Node*);
void fn_802AEC24(Node*, M4*);                 // in a2=16
}
// Blend the pose of the node list of a channel towards the rest pose by t = num / den (clamped to 0..1): nodes without
// a baked transform (+0xde == 0) are slerped from their matrix to identity; the others are re-evaluated (fn_802AE4D8 /
// fn_802AD030), their rotation blended and the scale and translation lerped, then set back with fn_802AEC24.
extern "C" void fn_802B0510(char* a0, Inst* inst, int a2, int num, int den, unsigned flags, int idx, int unused)
{
    float t = (float)num / (float)den;
    if (t <= 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    float it = 1.0f - t;
    fn_802B0424(a0, inst, idx, flags);
    for (Node* n = inst->channels[idx].first; n; n = n->next) {
        PORT_TEMP0(M4, ident);
        PORT_TEMP0(Pose, p0);
        PORT_TEMP0(Pose, p1);
        PORT_TEMP0(Pose, q);
        if (n->bytes[2] == 0) {
            if (!n->local.IsIdentity() && !(n->flags & 0x200000)) {
                fn_802B0C60(&n->local, &p0);
                ident.SetIdentity();
                fn_802B0C60(&ident, &p1);
                fn_8020F514(&p0.rot, &p1.rot, t, &q.rot);
                fn_8020FA64(&q.rot, &n->local);
                fn_802AD2A8(n);
            }
        } else {
            PORT_TEMP0(M4, a);
            PORT_TEMP0(M4, b);
            PORT_TEMP0(M4, r);
            fn_802AE4D8(n, &a);
            fn_802B0C60(&a, &p0);
            Vec3f s0;
            Vec3f s1 = a.Row(0);
            const Vec3f& r1 = s1;
            s0.Set(Len(r1), Len(a.Row(1)), Len(a.Row(2)));
            if (n->track) {
                fn_802AD030(n->track, n, &n->local, a2, (flags >> 4) & 1, &s1);
            } else {
                n->local.SetIdentity();
                s1.Set(1.0f, 1.0f, 1.0f);
            }
            fn_802AE4D8(n, &b);
            fn_802B0C60(&b, &p1);
            fn_8020FC30(&p0.rot, &p1.rot, t, &q.rot);
            fn_8020FA64(&q.rot, &r);
            Vec3f pos(p0.pos.x * it + p1.pos.x * t, p0.pos.y * it + p1.pos.y * t, p0.pos.z * it + p1.pos.z * t);
            Vec3f s = s0 * it + s1 * t;
            r.SetPos(pos);
            r.PreScale(s);
            fn_802AEC24(n, &r);
        }
    }
}
