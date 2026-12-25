#include "port/types.h"
struct M4;
extern "C" M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
struct M4 { F32 m[4][4]; M4() {} };
// 3x3 matrix, row vectors (v * M).
struct M33 {
    F32 m[9];
    M33() {}
    // rotation part of a 4x4
    M33(const M4& a) {
        m[0] = a.m[0][0]; m[1] = a.m[0][1]; m[2] = a.m[0][2];
        m[3] = a.m[1][0]; m[4] = a.m[1][1]; m[5] = a.m[1][2];
        m[6] = a.m[2][0]; m[7] = a.m[2][1]; m[8] = a.m[2][2];
    }
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    void Transpose() {
        M33 t;
        t.m[0] = m[0]; t.m[1] = m[3]; t.m[2] = m[6];
        t.m[3] = m[1]; t.m[4] = m[4]; t.m[5] = m[7];
        t.m[6] = m[2]; t.m[7] = m[5]; t.m[8] = m[8];
        *this = t;
    }
    M33 operator*(const M33& r) const {
        M33 t;
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        return t;
    }
};
struct Node { char a[0x40]; M4 world; };
struct Obj { char a[0xc0]; GP(Obj) parent; char b[0x14]; GP(Node) node; };
// rotation of the object relative to its parent
extern "C" void fn_802AC4EC(Obj* o, M33* out)
{
    if (o->parent) {
        M33 a(o->node->world);
        M33 p(o->parent->node->world);
        p.Transpose();
        *out = p * a;
    } else
        out->SetIdentity();
}
