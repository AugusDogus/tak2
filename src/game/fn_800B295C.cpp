// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff_c: retmod=fn_800B6218:3 zeroish=fn_8023B99C nullish=fn_80092DFC,fn_801CB92C frange=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_80405C20;
extern GP(char) lbl_80404F64;
extern F32 lbl_804050C8;
extern S32 lbl_804050CC;
extern F32 lbl_80406F88;
extern char lbl_804050C4;
extern char lbl_80405F88[4];
extern char lbl_803D5340[], lbl_803D53E4[];
extern char lbl_803A13B0[];
char* fn_80092DFC(char*);
void fn_801CA53C(char*, char*, int);
void fn_800B4DAC(char*);
void fn_80252418(char*);
float fn_801CDFCC(char*, float, float);
void fn_802068F8(char*, Vec3f*);   // in a2=3
void fn_800B6374(char*);
int fn_8023B764(char*, int, int, int, int, int, int);
void fn_800B65C8(char*, int);
int fn_8023B99C(char*, const char*);
int fn_800B6218(char*);
Vec3f fn_8023BE98(char*, int);   // out a1=3
char* fn_801CB92C(char*, const char*, int, int);
int fn_8023B9D0(char*, int);
int fn_80285C44(char*, char*, int, Vec3f*, float, float);
int fn_80286054(const char*, char*, int, float, float);
void fn_800B5C74(char*);
int fn_8028AC10();
void fn_8023C384(char*, int);
int fn_8028DAB4(const char*, int, int, int, int, int, int, float, float);
int fn_80291AE4(int, int);
int fn_80291AAC(int, S32*);   // in a2=1
void fn_800CA9FC(char*, float, float, float, float);
void fn_800B83D0(char*);
}
struct Actor { char pad[0x30]; VS8(a) VS3(b) virtual void s11(int); };
#define RND(a, b) fn_801CDFCC(lbl_80405F88, (a), (b))

// Actor (+0x824 kind) initialisation: flags, effects and attachment slots; returns fn_80092DFC's result.
extern "C" char* fn_800B295C(char* p) {
    F(S32, p, 0x10) = F(S32, p, 0x10) | lbl_80405C20;
    char* r25 = fn_80092DFC(p);
    lbl_804050C8 = (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) == 7) ? 50.0f : 250.0f;
    fn_801CA53C(lbl_803D5340, p + 0x194, 0x20000);
    if (r25 != 0) {
        fn_800B4DAC(p);
        if (F(S32, p, 0x85c) != 0) {
            ((Actor*)p)->s11(1);
            fn_80252418(p);
        }
        PORT_TEMP0(Vec3f, V);
        Vec3f* pv = &V;
        if (F(S32, p, 0x87c) != 0) {
            V.x = RND(0.85f, 1.25f);
            pv->y = RND(0.85f, 1.25f);
            pv->z = V.x;
            fn_802068F8(p, pv);
        } else {
            V.x = 1.0f;
            pv->z = 1.0f;
            pv->y = 1.0f;
            fn_802068F8(p, pv);
        }
        if (F(S32, p, 0x824) == 0xb && F(S32, p, 0x868) != 0) {
            float f = F(F32, p, 0x854);
            V.x = f;
            pv->z = f;
            pv->y = f;
            fn_802068F8(p, pv);
        }
        fn_800B6374(p);
        int id = F(S32, p, 0x824);
        if (id == -1) return 0;
        char* row = lbl_803A13B0 + id * 0x18;
        F(S32, p, 0x8f0) = 0;
        fn_8023B764(p, F(S32, row, 8), F(S32, row, 0xc), F(S32, row, 0x10), F(U16, row, 0x14), 0, 0xffff);
        F(S32, p, 0x96c) = 0;
        fn_800B65C8(p, 0);
        float zero = 0.0f;
        F(S32, p, 0x944) = -1;
        F(F32, p, 0x948) = -1.0f;
        F(S32, p, 0x960) = 0;
        F(F32, p, 0x968) = zero;
        F(S32, p, 0x94c) = 0;
        F(S32, p, 0xa20) = 0;
        F(S32, p, 0xa24) = 0;
        F(F32, p, 0x964) = zero;
        int b = fn_8023B99C(p, id == 4 ? "neck6" : id == 10 ? "neck5" : "shield");
        if (b != 0) {
            int t = fn_800B6218(p);
            if (t != 0 || F(S32, p, 0x824) == 4 || F(S32, p, 0x824) == 10) {
                Vec3f Q(zero, zero, zero);
                Vec3f pos = fn_8023BE98(p, b);
                V = pos;
                switch (F(S32, p, 0x824)) {
                case 0: {
                    char* ex = fn_801CB92C(lbl_803D53E4, "TikimenGrunt_Shield", 0, 0);
                    Q.z = lbl_80406F88 * 45.0f;
                    char* q = F(GP(char), ex, 0);
                    F(S32, p, 0xa80) = fn_80285C44(q, p, fn_8023B9D0(p, b), &Q, zero, zero);
                    break;
                }
                case 4:
                case 10: {
                    char* ex = fn_801CB92C(lbl_803D53E4, "DreamMana", 0, 0);
                    char* q = F(GP(char), ex, 0);
                    F(S32, p, 0xa80) = fn_80285C44(q, p, fn_8023B9D0(p, b), &Q, 0.7f, zero);
                    F(S32, p, 0x990) = fn_80286054("NMHappyBallTrail", p, fn_8023B9D0(p, b), zero, 1.0f);
                    break;
                }
                default:
                    break;
                }
            } else {
                F(S32, p, 0xa80) = t;
            }
        } else {
            F(S32, p, 0xa80) = b;
        }
        fn_800B5C74(p);
        F(S32, p, 0xd8) = fn_8028AC10();
        fn_8023C384(p, 1);
        F(S32, p, 0xac4) = 0;
        if (F(S32, p, 0x824) == 0) {
            int n = fn_8023B99C(p, "brow");
            lbl_804050C4 = (char)n;
            F(S32, p, 0xad4) = 1;
            S32* s = (S32*)(p + 0xacc);
            do {
                int h = fn_8028DAB4("WoodyEyeGlow", 0, 0, 0, 0, 0, 0, 1.0f, 1.0f);
                *s = h;
                if (h == 0) F(S32, p, 0xad4) = 0;
                s++;
            } while ((int)PORT_ADDR(s) <= (int)PORT_ADDR(p + 0xad0));
            if (F(S32, p, 0xad4) == 0) {
                S32* u = (S32*)(p + 0xacc);
                do {
                    int h = *u;
                    u++;
                    if (h != 0) fn_80291AE4(h, 0);
                } while ((int)PORT_ADDR(u) <= (int)PORT_ADDR(p + 0xad0));
            }
            if (F(S32, p, 0xad4) != 0) {
                int w = lbl_804050CC;
                int a = w;
                fn_80291AAC(F(S32, p, 0xacc), &a);
                a = lbl_804050CC;
                fn_80291AAC(F(S32, p, 0xad0), &a);
                F(S32, p, 0xad8) = 0;
            }
        }
        if (F(S32, p, 0x824) == 0xb) F(S32, p, 0x944) = 0;
        fn_800CA9FC(p, zero, zero, zero, zero);
        F(S32, p, 0x904) = 0;
    }
    fn_800B83D0(p);
    return r25;
}
