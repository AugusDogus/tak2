// ppcdiff-run: PPC_POKE=a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92610008=3,0x9261003c=0x92620000,a1+0x40c=0x92700000,0x92700030=0,0x92700078=0,0x92700038=0x3f800000,0x92700040=0x40000000,0x927000d0=0x40000000,0x927000d8=0x3f800000,a1+0x444=0x3f000000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92610008=3,0x9261003c=0x92620000,a1+0x40c=0x92700000,0x92700030=0,0x92700078=0,0x92700038=0x3f800000,0x92700040=0x40000000,0x927000d0=0x40000000,0x927000d8=0x3f800000,0x92700030=1,0x92700078=1,a1+0x444=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92610008=3,0x9261003c=0x92620000,a1+0x40c=0x92700000,0x92700030=0,0x92700078=0,0x92700038=0x3f800000,0x92700040=0x40000000,0x927000d0=0x40000000,0x927000d8=0x3f800000,0x92610008=1,0x92700038=0,0x92700040=0,a1+0x444=0xbf800000
// ppcdiff-run: PPC_POKE=a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92610008=3,0x9261003c=0x92620000,a1+0x40c=0x92700000,0x92700030=0,0x92700078=0,0x92700038=0x3f800000,0x92700040=0x40000000,0x927000d0=0x40000000,0x927000d8=0x3f800000,0x92610000=0x92630000,0x92630000=0,0x9263017c=0,0x92630008=2,0x9263003c=0x92640000,a1+0x444=0x3f000000
// ppcdiff-run: PPC_POKE=a1+0xa0=0
#include "port/types.h"
#include "math/vec.h"
struct M4;
extern "C" {
extern U32 lbl_80407058, lbl_8040705C, lbl_80407060, lbl_80407064;   // segment flag bits
float fn_8018D424(float);   // sinf
float fn_8018D25C(float);   // cosf
M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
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
// One segment of a simulated chain; settings for one link are written through range-checked setters.
struct ChainBody { S32 f0; U32 flags; char p8[0x54 - 8]; F32 invMass; F32 f58; F32 stiff, damp; F32 size; char p68[4]; };
struct Chain {
    GP(Chain) child;
    char p4[4];
    S32 count;
    char pc[0x3c - 0xc];
    GP(ChainBody) bodies;
    F32 f40, f44;
    char p48[0x74 - 0x48];
    S32 f74;
    char p78[0xe8 - 0x78];
    Vec3f force;
    char pf4[0x17c - 0xf4];
    GP(Chain) next;
    int Count() const { return count; }
    Chain* Next() { if (child) return child; return next; }
    void SetMass(int i, float m)
    {
        if (i >= 0 && i < count) {
            if (!IsZero(m, 1.0f)) bodies[i].invMass = 1.0f / m;
        }
    }
    void SetSpring(int i, float a, float b)
    {
        if (i >= 0 && i < count) {
            bodies[i].stiff = a;
            bodies[i].damp = b;
        }
    }
    void SetSize(int i, float s) { if (i >= 0 && i < count) bodies[i].size = s; }
    void SetFlags(int i, U32 f) { if (i >= 0 && i < count) bodies[i].flags = f; }
};
struct Range { F32 lo; F32 f4; F32 hi; F32 fc; };
struct ChainDef {
    char p0[0x20];
    F32 f20; char p24[4]; F32 f28; char p2c[4];
    S32 f30; char p34[4];
    Range mass, stiff, damp, size;
    S32 f78; char p7c[4];
    S32 f80; char p84[0x90 - 0x84];
    Vec3f pos; char p9c[0xa8 - 0x9c];
    Vec3f rot; char pb4[0xc0 - 0xb4];
    Vec3f force; char pcc[4];
    F32 fadeTime; char pd4[4];
    F32 speed;
};
struct ChainModel { GP(Chain) root; };
struct Obj {
    char p0[0xa0];
    GP(ChainModel) chain;
    char pa4[0x40c - 0xa4];
    GP(ChainDef) def;
    char p410[0x434 - 0x410];
    S32 f434;
    char p438[0x444 - 0x438];
    F32 fade;
};
extern "C" {
int fn_8024FA6C(Chain*, int, M4*);
int fn_80239E38(ChainModel*, float);
}

// Copies the settings of an object's definition (+0x40c) to every chain of its chain model: the placement matrix
// from three angles and a position, and per link the mass, spring and size values, spread linearly from the first
// to the last link.
extern "C" void fn_8009D3D8(Obj* p)
{
    if (!p->chain) return;
    for (Chain* n = p->chain->root; n; n = n->Next()) {
        n->f40 = p->def->f20;
        n->f44 = p->def->f28;
        n->f74 = p->def->f80;
        PORT_TEMP0(M4, m);
        m.SetEuler(p->def->rot);
        m.SetPos(p->def->pos);
        fn_8024FA6C(n, p->f434, &m);
        n->force = p->def->force;
        float step = 1.0f / (float)(n->count - 1);
        float dMass = step * (p->def->mass.hi - p->def->mass.lo);
        float dStiff = step * (p->def->stiff.hi - p->def->stiff.lo);
        float dDamp = step * (p->def->damp.hi - p->def->damp.lo);
        float dSize = step * (p->def->size.hi - p->def->size.lo);
        for (int i = 1; i < n->Count(); i++) {
            n->SetMass(i, dMass * (float)(i - 1) + p->def->mass.lo);
            n->SetSpring(i, dStiff * (float)(i - 1) + p->def->stiff.lo, dDamp * (float)(i - 1) + p->def->damp.lo);
            n->SetSize(i, dSize * (float)(i - 1) + p->def->size.lo);
            U32 kind = p->def->f30 ? lbl_80407060 | lbl_8040705C : lbl_80407060 | lbl_80407058;
            U32 f = kind;
            if (p->def->f78) f |= lbl_80407064;
            n->SetFlags(i, f);
        }
    }
    float speed = p->def->speed;
    if (p->fade > 0.0f) speed *= 1.0f - p->fade / p->def->fadeTime;
    fn_80239E38(p->chain, speed);
}
