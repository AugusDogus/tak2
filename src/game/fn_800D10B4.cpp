// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8029AC10=0x92600000,fn_8023B9D0=0x92800000 PPC_POKE=a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x80=0x92700000,0x92700000=0,0x92700094=0x92710000,0x9271000c=5,0x803D6A94=5,0x926002c8=0,0x926002cc=0,0x926002d0=0x447a0000,0x926002c4=0x3f800000,0x926002a4=0x3f800000,0x926002a8=0x3f800000,0x926002ac=0x3f800000,a1+0xad8=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8029AC10=0x92600000,fn_8023B9D0=0x92800000 PPC_POKE=a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x80=0x92700000,0x92700000=0,0x92700094=0x92710000,0x9271000c=5,0x803D6A94=5,0x926002c8=0,0x926002cc=0,0x926002d0=0x447a0000,0x926002c4=0x3f800000,0x926002a4=0x3f800000,0x926002a8=0x3f800000,0x926002ac=0x3f800000,a1+0xad8=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8029AC10=0x92600000,fn_8023B9D0=0x92800000 PPC_POKE=a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x80=0x92700000,0x92700000=0,0x92700094=0x92710000,0x9271000c=5,0x803D6A94=5,0x926002c8=0,0x926002cc=0,0x926002d0=0x447a0000,0x926002c4=0x3f800000,0x926002a4=0xbf800000,0x926002a8=0xbf800000,0x926002ac=0xbf800000,a1+0xad8=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8029AC10=0x92600000,fn_8023B9D0=0x92800000 PPC_POKE=a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x80=0x92700000,0x92700000=0,0x92700094=0x92710000,0x9271000c=5,0x803D6A94=5,0x926002c8=0,0x926002cc=0,0x926002d0=0x447a0000,0x926002c4=0x3f800000,0x926002a4=0xbf800000,0x926002a8=0xbf800000,0x926002ac=0xbf800000,a1+0xad8=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8029AC10=0x92600000,fn_8023B9D0=0x92800000 PPC_POKE=a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x80=0x92700000,0x92700000=0,0x92700094=0x92710000,0x9271000c=5,0x803D6A94=5,0x926002c8=0,0x926002cc=0,0x926002d0=0x447a0000,0x926002c4=0x41000000,0x926002a4=0x3f800000,0x926002a8=0x3f800000,0x926002ac=0x3f800000,a1+0xad8=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8029AC10=0x92600000,fn_8023B9D0=0x92800000 PPC_POKE=a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x80=0x92700000,0x92700000=0,0x92700094=0x92710000,0x9271000c=5,0x803D6A94=5,0x926002c8=0,0x926002cc=0,0x926002d0=0x447a0000,0x926002c4=0x41000000,0x926002a4=0x3f800000,0x926002a8=0x3f800000,0x926002ac=0x3f800000,a1+0xad8=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8029AC10=0x92600000,fn_8023B9D0=0x92800000 PPC_POKE=a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x80=0x92700000,0x92700000=0,0x92700094=0x92710000,0x9271000c=5,0x803D6A94=5,0x926002c8=0,0x926002cc=0,0x926002d0=0x447a0000,0x926002c4=0x41000000,0x926002a4=0xbf800000,0x926002a8=0xbf800000,0x926002ac=0xbf800000,a1+0xad8=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8029AC10=0x92600000,fn_8023B9D0=0x92800000 PPC_POKE=a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x80=0x92700000,0x92700000=0,0x92700094=0x92710000,0x9271000c=5,0x803D6A94=5,0x926002c8=0,0x926002cc=0,0x926002d0=0x447a0000,0x926002c4=0x41000000,0x926002a4=0xbf800000,0x926002a8=0xbf800000,0x926002ac=0xbf800000,a1+0xad8=1
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff: static eye=lbl_803BF77C _.tmp_0=lbl_80405BA4
#include "port/types.h"
#include "math/vec.h"
struct M4;
extern "C" M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
struct M4 {
    F32 m[4][4];
    Vec3f Fwd() const { return Vec3f(m[2][0], m[2][1], m[2][2]); }
    Vec3f Xform(const Vec3f& v) const
    {
        float x = v.x, y = v.y, z = v.z;
        return Vec3f(x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0],
                     x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1],
                     x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2]);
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
};
struct Color { U8 r, g, b, a; };
struct Def { char p0[0xc]; S32 id; };
struct Model { U16 f0; U16 flags; char p4[0xc]; M4 mtx; char p50[0x94 - 0x50]; GP(Def) def; };
struct View { char p0[0x284]; M4 mtx; Vec3f pos; };
struct Creature {
    char p0[0x34];
    Vec3f pos;              // 0x34
    char p40[0x80 - 0x40];
    GP(Model) model;        // 0x80
    char p84[0xacc - 0x84];
    U32 glow[2];            // 0xacc, eye glow handles
    char pad4[4];
    S32 glowOn;             // 0xad8 (0xad4 unused)
    F32 phase;              // 0xadc
    const Vec3f& Pos() const { return pos; }
};
extern "C" {
extern F32 lbl_803D5278[];               // time step
extern S32 lbl_803D6A94[];               // id of the model definition that has the glow
extern S32 lbl_80405F88;                 // random seed
extern Color lbl_804050CC, lbl_804050D0; // off and on colours
extern U8 lbl_804050C4;                  // node index
View* fn_8029AC10(int);                  // view of player n
int fn_80291AAC(unsigned, Color);        // sprite colour
int fn_802918DC(unsigned, const Vec3f&);       // sprite position
int fn_80291A40(unsigned, const Vec3f&);       // sprite direction
float fn_801CDFCC(S32*, float, float);
const M4* fn_8023B9D0(Creature*, int);   // node matrix
float fn_8018D424(float);                // sinf
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }

// Eye glow of a creature (two sprites at +0xacc): shown while its model is drawn, near (10 units) and faced by the
// view; placed at the head node, tinted with an alpha that falls with distance and flickers (+0xadc phase).
extern "C" void fn_800D10B4(Creature* p)
{
    float dist2 = LenSq(fn_8029AC10(0)->pos - p->Pos());
    if ((p->model->flags & 1) || p->model->def->id != lbl_803D6A94[0] || !(dist2 <= 100.0f)) {
        if (p->glowOn) {
            fn_80291AAC(p->glow[0], lbl_804050CC);
            fn_80291AAC(p->glow[1], lbl_804050CC);
            p->glowOn = 0;
        }
        return;
    }
    float dt = lbl_803D5278[0];
    p->phase += dt * fn_801CDFCC(&lbl_80405F88, 1.5f, 4.0f);
    if (!p->glowOn) p->phase = 0.0f;
    PORT_TEMP0(M4, m);
    m.Mul(*fn_8023B9D0(p, lbl_804050C4), p->model->mtx);
    PORT_TEMP(Vec3f, d)(m.Fwd());
    if (!(Dot(d, fn_8029AC10(0)->mtx.Fwd()) > 0.0f)) {
        fn_80291AAC(p->glow[0], lbl_804050CC);
        fn_80291AAC(p->glow[1], lbl_804050CC);
        return;
    }
    d.Normalize();
    float a = 127.5f;
    float len = fn_8018CF54(dist2);
    if (!(len <= 5.0f)) a *= (len - 5.0f) * 0.2f * -0.8f + 1.0f;
    for (int i = 0; i < 2; i++) {
        static Vec3f eye[2] = { Vec3f(0.06f, 0.89f, 0.18f), Vec3f(-0.06f, 0.89f, 0.18f) };
        fn_802918DC(p->glow[i], m.Xform(eye[i]));
        fn_80291A40(p->glow[i], d);
        lbl_804050D0.a = (U8)(int)(a * __builtin_fabsf(fn_8018D424(p->phase)));
        fn_80291AAC(p->glow[i], lbl_804050D0);
    }
    p->glowOn = 1;
}
