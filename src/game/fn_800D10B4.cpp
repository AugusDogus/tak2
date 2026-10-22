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
// ppcdiff: static tbl=lbl_803BF77C _.tmp_0=lbl_80405BA4
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" float lbl_8035CFAC[];
#define VEC_ONE lbl_8035CFAC[0]
#include "math/vec.h"
#include "game/m4.h"
extern "C" {
extern F32 lbl_8035CF9C[];
extern F32 lbl_8035CFA0[];
extern F32 lbl_8035CFA4[];
extern F32 lbl_8035CFA8[];
extern F32 lbl_8035CFB0[];
extern F32 lbl_8035CFB4[];
extern F32 lbl_8035CFB8[];
extern F32 lbl_8035CFBC[];
extern F32 lbl_8035CFC0[];
extern F32 lbl_8035CFC4[];
extern F32 lbl_8035CFC8[];
extern F32 lbl_803D5278[];
extern S32 lbl_803D6A94;
extern S32 lbl_80405F88;
extern S32 lbl_804050CC;
extern S32 lbl_804050D0;
extern U8 lbl_804050D3;
extern U8 lbl_804050C4;
char* fn_8029AC10(int);  // returns &lbl_803D5340
void fn_80291AAC(int, S32*);   // in a2=1
float fn_801CDFCC(int*, float, float);
char* fn_8023B9D0(char*, int);
void fn_8000FBA0(void*, void*);
void fn_802918DC(int, Vec3f*);
void fn_80291A40(int, Vec3f*);
float fn_8018D424(float);
}

// Feedback of the grapple rope ends (two handles at +0xacc): near enough and facing the camera
// the ends get positioned in the object's inverse frame and tinted by distance and a flicker
// (+0xadc phase); otherwise (far, hidden or backfacing) both are sent the stop message.
static inline float Abs(float x) { return __builtin_fabs(x); }

extern "C" void fn_800D10B4(char* p) {
    char* q = fn_8029AC10(0);
    Vec3f d = F(Vec3f, q, 0x2c4) - F(Vec3f, p, 0x34);
    float dist2 = (d * d).Ref().Sum();
    char* me = F(GP(char), p, 0x80);
    if (!(F(U16, me, 2) & 1) && F(S32, F(GP(char), me, 0x94), 0xc) == lbl_803D6A94 &&
        dist2 <= lbl_8035CF9C[0]) {
        float dt = lbl_803D5278[0];
        float r = fn_801CDFCC(&lbl_80405F88, lbl_8035CFA0[0], lbl_8035CFA4[0]);
        float ph = dt * r + F(F32, p, 0xadc);
        int on = F(S32, p, 0xad8);
        F(F32, p, 0xadc) = ph;
        if (on == 0) F(F32, p, 0xadc) = lbl_8035CFA8[0];
        char* t = fn_8023B9D0(p, lbl_804050C4);
        M4 X;
        MulAffine(X, F(M4, t, 0), F(M4, F(GP(char), p, 0x80), 0x10), lbl_8035CFA8[0], lbl_8035CFAC[0]);
        M4 Inv;
        fn_8000FBA0(&Inv, &X);
        d = Vec3f(Inv.m[2][0], Inv.m[2][1], Inv.m[2][2]);
        char* q2 = fn_8029AC10(0) + 0x284;
        Vec3f W = F(Vec3f, q2, 0x20);
        float dot = (d * W).Ref().Sum();
        if (!(dot > lbl_8035CFA8[0])) {
            PORT_TEMP0(S32, tmp); tmp = lbl_804050CC;
            fn_80291AAC(F(S32, p, 0xacc), &tmp);
            tmp = lbl_804050CC;
            fn_80291AAC(F(S32, p, 0xad0), &tmp);
            return;
        }
        d.Normalize();
        float f29 = lbl_8035CFB0[0];
        float len = fn_8018CF54(dist2);
        if (len > lbl_8035CFB4[0]) f29 = ((len - lbl_8035CFB4[0]) * lbl_8035CFB8[0] + lbl_8035CFAC[0]) * f29;
        for (int i = 0; i < 2; i++) {
            static Vec3f tbl[2] = {
                Vec3f(lbl_8035CFBC[0], lbl_8035CFC0[0], lbl_8035CFC4[0]),
                Vec3f(lbl_8035CFC8[0], lbl_8035CFC0[0], lbl_8035CFC4[0]),
            };
            Vec3f v = tbl[i];
            Vec3f P(v.x * Inv.m[0][0] + v.y * Inv.m[1][0] + v.z * Inv.m[2][0] + Inv.m[3][0],
                    v.x * Inv.m[0][1] + v.y * Inv.m[1][1] + v.z * Inv.m[2][1] + Inv.m[3][1],
                    v.x * Inv.m[0][2] + v.y * Inv.m[1][2] + v.z * Inv.m[2][2] + Inv.m[3][2]);
            fn_802918DC(F(S32, p, 0xacc + i * 4), &P);
            fn_80291A40(F(S32, p, 0xacc + i * 4), &d);
            float s = fn_8018D424(F(F32, p, 0xadc));
            volatile int alpha = (int)(f29 * Abs(s));     // through a signed int, as the original (fctiwz, low byte)
            ((U8*)&lbl_804050D0)[3] = (U8)alpha;        // the alpha byte of the colour word read just below
            PORT_TEMP0(S32, msg); msg = lbl_804050D0;
            fn_80291AAC(F(S32, p, 0xacc + i * 4), &msg);
        }
        F(S32, p, 0xad8) = 1;
    } else {
        if (F(S32, p, 0xad8) != 0) {
            PORT_TEMP0(S32, tmp); tmp = lbl_804050CC;
            fn_80291AAC(F(S32, p, 0xacc), &tmp);
            tmp = lbl_804050CC;
            fn_80291AAC(F(S32, p, 0xad0), &tmp);
            F(S32, p, 0xad8) = 0;
        }
    }
}
