#include "port/types.h"
#include "game/vtab.h"
extern "C" float sqrtf(float);
struct Seg {
    F32 x, y, z;
    // length of the x, y part
    float Length() const { return sqrtf(x * x + y * y); }
};
struct V3 {
    F32 x, y, z;
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
    void One() { x = 1.0f; y = 1.0f; z = 1.0f; }
};
struct M4 {
    F32 m[16];
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
struct Joint { F32 f0; S32 i4, i8; char pad[0x68 - 0xc]; F32 len; };
struct Node { S32 parent; char pad[0x34 - 4]; };
struct P { char pad0; U8 b1; U16 h2; char pad[0x78 - 4]; GP(S32) p78; };
struct Base {
    char pad0[8];
    S32 n;
    GP(Node) nodes;
    S32 i10;
    F32 f14;
    char pad1[0x34 - 0x18];
    VS6(a)
    virtual void Done();
};
struct O : Base {
    char pad2[4];
    GP(Joint) j;
    F32 f40, f44;
    char pad3[0x74 - 0x48];
    S32 i74, i78;
    U8 b7c;
    char pad4[0x8c - 0x7d];
    V3 v8c, v98;
    S32 ia4;
    M4 ma8;
    V3 ve8;
    S32 if4;
    M4 mf8, m138;
    F32 f178;
};
extern "C" {
int BoneChain__CheckParent(O*, int, S32, Seg*);
float sqrtf(float);
}
extern "C" int fn_80248F70(O* o, P* p, int a)
{
    if (o->j[0].i8 == 0 && o->nodes[0].parent != 0) {
        o->j[0].i8 = o->nodes[0].parent;
        o->j[0].i4 = 1;
    }
    float K = 0.0f;
    int sel;
    if (p->b1 & 0x20) {
        sel = 0;
    } else if (!(p->h2 & 4)) {
        sel = (int)p->p78;
    } else {
        S32* t = p->p78;
        if (!(K >= ((F32*)t)[2])) sel = t[0];
        else if (!(K >= ((F32*)t)[3])) sel = t[1];
        else sel = t[2];
    }
    Seg v;
    o->f14 = 0.0f;
    if (!BoneChain__CheckParent(o, 1, sel, &v)) return 0;
    o->j[0].len = v.Length();
    o->j[1].len = o->j[0].len;
    for (int i = 2; i < o->n; i++) {
        if (!BoneChain__CheckParent(o, i, sel, &v)) return 0;
        o->j[i].len = v.Length();
        o->j[i - 1].len += o->j[i].len;
        o->j[i - 1].len *= 0.5f;
    }
    o->f14 = sqrtf(o->f14);
    o->i74 = 0;
    o->i78 = 0;
    o->b7c = 0;
    o->f40 = 300.0f;
    o->f44 = 1.0f;
    o->v8c.Zero();
    o->v98.Zero();
    o->ia4 = 0;
    o->ma8.SetIdentity();
    o->ve8.One();
    o->mf8.SetIdentity();
    o->m138.SetIdentity();
    o->f178 = 1.0f;
    o->i10 = a;
    o->Done();
    return 1;
}
