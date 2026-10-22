// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=0 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=1 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=1,0x921028c0=1 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=0,0x921028c0=1 PPC_RET=fn_802ABEEC=0,fn_80119BE8=0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=1 PPC_RET=fn_802ABEEC=0,fn_80119BE8=0
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=1 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=0,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=1,a1+0x1f8=0,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=1,a1+0x1f8=0,0x921028c0=1 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=1 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=1 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=1,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=1,0x921028c0=1 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=1,a1+0x1f8=1,0x921028c0=1 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=1 PPC_RET=fn_802ABEEC=0,fn_80119BE8=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=0,a1+0x1f8=0,0x921028c0=0 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x214=0,a1+0xf0=0x92100000,0x92102824=0,a1+0x1fc=1,a1+0x1f8=0,0x921028c0=1 PPC_RET=fn_802ABEEC=0x1b00,fn_80119BE8=1 PPC_SEEDSTUB=1
// ppcdiff: vfill=3 vstk=0
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff_c: vsret=3 vargs=3 frange=8 zeroish=fn_80119BE8
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D525C[];
extern float lbl_80364D84[], lbl_80364D88[], lbl_80364D8C[], lbl_80364D90[], lbl_80364D94[], lbl_80364D98[];
extern char lbl_80364770[];
void fn_80136478(char*);
void fn_801550F8(char*, float);
void fn_80161B04(char*);
float fn_8026BB1C(char*);
int fn_802ABEEC(char*, int);
int fn_80119BE8(char*, int);
void fn_801150F4(char*, const char*, int, int);
void fn_8023BDC4(char*, int, float);
void fn_8010F108(char*, int);
void fn_8010F7AC(char*, int);
void fn_801187FC(char*, int, int, int, int, int);
void fn_8020D3A0(char*, Vec3f*, int, int, int);
void fn_80294BF0(char*);
}
// Follow-target object (vptr at +0x14): slot 1 gives a position for time t, slot 2 sets t, slot 9 steps it.
struct Path { char pad[0x14]; VS1(a) virtual Vec3f s1(float); virtual Vec3f s2(float); VS6(b) virtual void s9(float); };
struct World { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void s17(); VS8(d) VS8(e) VS7(f) virtual char* s40_(); };
#define G F(GP(char), p, 0)
#define P F(GP(Path), p, 0x20c)

// Per-frame update of the rope/zipline follower p (path +0x20c, time +0x210, owner +0xf0).
extern "C" void fn_80161274(char* p) {
    float dt = F(F32, lbl_803D525C, 0x1c);
    fn_80136478(F(GP(char), p, 0xf0));
    fn_801550F8(p + 0x110, lbl_80364D84[0]);
    fn_80161B04(p);
    char* o = F(GP(char), p, 0x214);
    if (o != 0) {
        P->s9(lbl_80364D88[0]);
        F(F32, p, 0x210) = dt * lbl_80364D8C[0] + F(F32, p, 0x210);
        if (F(F32, p, 0x210) > fn_8026BB1C(F(GP(char), p, 0x20c))) {
            F(S32, F(GP(char), p, 0xf0), 0x2824) = 0;
            F(S32, p, 0x214) = 0;
            Vec3f v = P->s1(fn_8026BB1C(F(GP(char), p, 0x20c)));
            Vec3f* vel = &F(Vec3f, G, 0x64);
            vel->x = lbl_80364D90[0]; vel->z = lbl_80364D90[0]; vel->y = lbl_80364D90[0];
            F(Vec3f, G, 0x34) = v;
            F(Vec3f, F(GP(char), p, 0xf0), 0x2844) = v;
            ((World*)G)->s17();
            fn_8010F108(G, 1);
            fn_801187FC(G, 0x100, 0, 0, 0, 1);
        } else {
            F(S32, F(GP(char), p, 0xf0), 0x2824) = 0;
            Vec3f v = P->s1(F(F32, p, 0x210));
            Vec3f d = v - F(Vec3f, G, 0x34);
            F(Vec3f, G, 0x64) = d;
            F(Vec3f, G, 0x34) = v;
            F(Vec3f, F(GP(char), p, 0xf0), 0x2844) = v;
            d = P->s2(F(F32, p, 0x210));
            fn_8020D3A0(G + 0x40, &d, 2, 1, 1);
            ((World*)G)->s17();
        }
    } else {
        if ((short)fn_802ABEEC(F(GP(char), G, 0x80), 0) == 0x1b00) goto tail;
        char* ow = F(GP(char), p, 0xf0);
        if (F(S32, ow, 0x2824) == 0) {
            if (F(S32, p, 0x1fc) != 0) {
                F(F32, p, 0x1f0) = F(F32, ow, 0x618);
                F(S32, p, 0x1fc) = 0;
            } else {
                float k = F(F32, lbl_803D525C, 0x28);
                float zero = lbl_80364D90[0];
                F(F32, p, 0x1f0) = zero;
                if (F(F32, ((World*)G)->s40_(), 4) < zero) {
                    if (fn_80119BE8(F(GP(char), G, 0x330), 4) != 0) {
                        fn_801150F4(G, lbl_80364770, 1, 0);
                    } else {
                        fn_801150F4(G, lbl_80364770, 0, 0);
                        F(S32, p, 0x1f8) = 0;
                    }
                }
                if (F(S32, p, 0x1f8) == 0) {
                    char* h = F(GP(char), p, 0xf0) + 0x128;
                    float a = (F(F32, h, 0x4e0) * F(F32, p, 0x1dc) + k * F(F32, h, 0x4d8)) / (F(F32, h, 0x4e0) + k);
                    F(F32, p, 0x1dc) = a;
                    float b = (F(F32, p, 0x1e0) * F(F32, h, 0x4e4) + a * k) / (F(F32, h, 0x4e4) + k);
                    F(F32, p, 0x1e0) = b;
                    if (!(b >= zero)) F(F32, p, 0x1e0) = zero;
                    if (F(F32, p, 0x1e0) >= lbl_80364D84[0]) F(F32, p, 0x1e4) = lbl_80364D84[0];
                    else F(F32, p, 0x1e4) = F(F32, p, 0x1e0);
                } else {
                    fn_8023BDC4(G, 0, -F(F32, p, 0x1f4) * lbl_80364D94[0] + lbl_80364D94[0]);
                }
            }
        } else if (F(S32, ow, 0x28c0) != 0) {
            F(GP(char), p, 0x38) = p + 0x180;
            F(S32, p, 0x1fc) = 1;
            float zero = lbl_80364D90[0];
            F(F32, p, 0x1e0) = zero;
            F(F32, p, 0x1e4) = zero;
            F(F32, p, 0x1dc) = F(F32, F(GP(char), p, 0xf0), 0x600);
            fn_801150F4(G, lbl_80364770, 0, 0);
            F(F32, p, 0x1f0) = zero;
            fn_8010F7AC(G, 0);
            if (F(S32, p, 0x1f8) != 0) F(S32, p, 0x1f8) = 0;
        }
    }
tail:
    if (F(S32, F(GP(char), p, 0xf0), 0x2824) != 0) fn_8010F7AC(G, 0);
    if (F(F32, p, 0x1dc) < F(F32, F(GP(char), p, 0xf0), 0x604) * lbl_80364D98[0]) {
        if (F(GP(char), p, 0x204) != 0) {
            fn_80294BF0(F(GP(char), p, 0x204));
            F(S32, p, 0x204) = 0;
        }
    }
}
