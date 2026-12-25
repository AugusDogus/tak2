// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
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
    M4 RelativeTo(const M4& p) const
    {
        const M4& a = *this;
        M4 r;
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
        return r;
    }
};
struct Node { char pad[0xc0]; GP(Node) parent; char pad2[0xd8 - 0xc4]; GP(M4) world; };
// The matrix of o relative to its parent.
extern "C" void fn_802AE88C(Node* o, M4* out)
{
    if (o->parent) {
        *out = o->world->RelativeTo(*o->parent->world);
    } else {
        *out = *o->world;
    }
}
