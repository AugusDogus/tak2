#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801CD9DC=0,fn_802AF19C=0 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_801CD9DC=0,fn_802AF19C=0 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
// ppcdiff-run: PPC_RET=fn_801CD9DC=0,fn_802AF19C=1 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_801CD9DC=0,fn_802AF19C=1 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
// ppcdiff-run: PPC_RET=fn_801CD9DC=0x91400000,fn_802AF19C=0 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_801CD9DC=0x91400000,fn_802AF19C=0 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
// ppcdiff-run: PPC_RET=fn_801CD9DC=0x91400000,fn_802AF19C=1 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_801CD9DC=0x91400000,fn_802AF19C=1 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
#include "math/vec.h"
struct M4;
extern "C" {
int fn_8000FBA0(M4*, M4*);
float fn_8018D424(float);   // sinf
float fn_8018D25C(float);   // cosf
int fn_8020E6CC(M4*, M4*);  // inverse
}
struct M4 {
    F32 m[4][4];
    M4() {}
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
struct Skel { char pad[0xd0]; GP(char) names; };
struct Model { GP(Skel) skel; };
struct Joint { F32 f0; S32 i4; char pad[0x54 - 8]; F32 f54, f58, f5c, f60, f64, len; };
struct O {
    S32 i0;
    GP(const char) name;
    S32 n;
    GP(Model) model;
    char pad10[0x3c - 0x10];
    GP(Joint) j;
    F32 f40, f44;
    Vec3f v48;
    char pad54[0x78 - 0x54];
    S32 i78;
    char bone[16];
    Vec3f pos, rot;
    S32 boneId;
    M4 local;
    Vec3f scale;
    S32 if4;
    M4 frame, inv;
    F32 f178;
};
// What the parameter database keeps of a chain.
struct JointVars { S32 i4; F32 f54, f5c, f60, f64; };
struct ChainVars {
    S32 n;
    GP(JointVars) j;
    F32 f40, f44;
    Vec3f v48;
    S32 i78;
    char bone[16];
    Vec3f pos, rot, scale;
    F32 f178;
    ChainVars() { n = 0; j = 0; }
};
extern "C" {
extern GP(char) lbl_804056D4;  // parameter database
extern char lbl_80381028[];    // vtable of ChainSet
struct ChainSet;
ChainSet* fn_801CD9DC(char*, const char*, int);   // find
void fn_801CDA94(void*);                         // base constructor
void fn_801CDB30(void*, const char*, const char*);
void fn_801CDA84(char*, void*);                    // add
char* fn_80190DEC(char*, const char*);
int fn_802AF19C(char*, U8*, const char*);
int fn_802AD9D8(char*, int);
}
struct SetBase { char p0[0x18]; GP(void) vt; char p1c[8]; SetBase() { fn_801CDA94(this); } };
struct ChainSet0 : SetBase { ChainSet0() { vt = lbl_80381028; } };
struct ChainSet : ChainSet0 {
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    ChainVars v;   // built after the vtable store
};
// Saves the chain's settings in the parameter database, or restores them; then rebuilds the root matrix from the Euler angles.
extern "C" void fn_8024929C(O* o)
{
    ChainSet* s = fn_801CD9DC(lbl_804056D4, o->name, 0x58);
    if (!s) {
        s = new ChainSet;
        PORT_F(GP(O), &s->v, 0) = o;
        fn_801CDB30(s, o->name, "var");
        fn_801CDA84(lbl_804056D4, s);
        ChainVars& v = s->v;
        v.n = o->n;
        v.j = (JointVars*)PORT_NEW_ARR(char, o->n * sizeof(JointVars));
        for (int i = 0; i < o->n; i++) {
            v.j[i].i4 = o->j[i].i4;
            v.j[i].f54 = o->j[i].f54;
            v.j[i].f5c = o->j[i].f5c;
            v.j[i].f60 = o->j[i].f60;
            v.j[i].f64 = o->j[i].f64;
        }
        v.f40 = o->f40;
        v.f44 = o->f44;
        v.v48 = o->v48;
        v.i78 = o->i78;
        fn_80190DEC(v.bone, o->bone);
        v.pos = o->pos;
        v.rot = o->rot;
        v.scale = o->scale;
        v.f178 = o->f178;
    } else {
        ChainVars& v = s->v;
        for (int i = 0; i < o->n; i++) {
            o->j[i].i4 = v.j[i].i4;
            o->j[i].f54 = v.j[i].f54;
            o->j[i].f5c = v.j[i].f5c;
            o->j[i].f60 = v.j[i].f60;
            o->j[i].f64 = v.j[i].f64;
        }
        o->f40 = v.f40;
        o->f44 = v.f44;
        o->v48 = v.v48;
        o->i78 = v.i78;
        fn_80190DEC(o->bone, v.bone);
        o->pos = v.pos;
        o->rot = v.rot;
        o->scale = v.scale;
        o->f178 = v.f178;
    }
    PORT_TEMP0(U8, id);
    if (fn_802AF19C(o->model->skel->names, &id, o->bone)) {
        o->boneId = fn_802AD9D8(o->model->skel->names, id);
        o->local.SetEuler(o->rot);
        o->local.SetPos(o->pos);
    } else {
        o->boneId = 0;
        o->frame.SetEuler(o->rot);
        o->frame.SetPos(o->pos);
        fn_8020E6CC(&o->frame, &o->inv);
    }
}
