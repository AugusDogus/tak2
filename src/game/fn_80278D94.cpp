#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
struct M4;
extern "C" int fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
struct M4 {
    F32 m[4][4];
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
        x = a.m[0][0]; y = a.m[0][1]; z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0]; y = a.m[1][1]; z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0]; y = a.m[2][1]; z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0]; y = a.m[3][1]; z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        fn_8000FBA0(this, &t);
    }
};
static inline Vec3f operator*(const Vec3f& v, const M4& M) {
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
                 v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
                 v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
}
struct Node { char pad0[0x10]; M4 mtx; };
struct Body { char pad0[0x34]; Vec3f pos; Mtx33 rot; char pad64[0x1c]; GP(Node) node; const Mtx33& Rot() const { return rot; } const Vec3f& Pos() const { return pos; } };
struct Light {
    char pad0[0x10];
    Vec3f pos;
    Vec3f base;
    char pad28[0xc];
    Vec3f local;
    Vec3f offset;
    char pad4c[0x14];
    F32 intensity;
    F32 flicker;
    F32 jitter;
    F32 jitterCm;
    U32 flags;
    char pad74[0x40];
    GP(Body) body;
    GP(M4) bone;
    const Vec3f& Local() const { return local; }
    const Vec3f& Offset() const { return offset; }
    const Vec3f& Base() const { return base; }
    void SetPos(const Vec3f& v) { pos = v; }
    int Attached() const { return body ? 1 : 0; }
};
extern "C" {
extern S32 lbl_803D5298[];
extern S32 lbl_80405F88;
float fn_801CDFCC(S32*, float lo, float hi);
}
// Animates a point light: flickering intensity, position on the body or bone it is attached to, random jitter around its base.
extern "C" void fn_80278D94(int, Light* l)
{
    if (lbl_803D5298[0] && (l->flags & 1)) {
        l->intensity = fn_801CDFCC(&lbl_80405F88, 1.0f - l->flicker, 1.0f);
        if (l->Attached()) {
            if (l->bone) {
                M4 m;
                m.Mul(*l->bone, l->body->node->mtx);
                l->SetPos(l->local * m + l->Offset());
            } else {
                l->pos = l->Local() * l->body->rot + l->body->pos + l->Offset();
            }
        }
        if (l->flags & 2) {
            Vec3f v(fn_801CDFCC(&lbl_80405F88, -1.0f, 1.0f), fn_801CDFCC(&lbl_80405F88, -1.0f, 1.0f), fn_801CDFCC(&lbl_80405F88, -1.0f, 1.0f));
            v *= l->jitter;
            l->pos = l->base + v;
        } else if (l->flags & 4) {
            Vec3f v(fn_801CDFCC(&lbl_80405F88, -1.0f, 1.0f), fn_801CDFCC(&lbl_80405F88, -1.0f, 1.0f), fn_801CDFCC(&lbl_80405F88, -1.0f, 1.0f));
            v *= l->jitterCm * 0.5f;
            l->pos = l->Base() + v;
        }
    }
}
