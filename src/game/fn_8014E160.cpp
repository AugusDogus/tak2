// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=1,0x92100090=1,0x92100114=0,0x92100038=0x41200000 PPC_RET=fn_801505CC=0xfffffffe,fn_80293088=1 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0x41200000,0x9210008c=1,0x92100090=0,0x92100114=0,0x92100038=0x41200000 PPC_RET=fn_801505CC=5,fn_80293088=0 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0x41200000,0x9210008c=0,0x92100090=0,0x92100114=0x3f800000,0x92100038=0x41200000 PPC_RET=fn_801505CC=5,fn_80293088=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=0,0x92100090=1,0x92100114=0x3f800000,0x92100038=0x41200000 PPC_RET=fn_801505CC=0xffffffff,fn_80293088=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0x41200000,0x9210008c=0,0x92100090=1,0x92100114=0x3f800000,0x92100038=0xc1200000 PPC_RET=fn_801505CC=5,fn_80293088=0 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=1,0x92100090=1,0x92100114=0x3f800000,0x92100038=0x41200000 PPC_RET=fn_801505CC=5,fn_80293088=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=0,0x92100090=1,0x92100114=0x3f800000,0x92100038=0x41200000 PPC_RET=fn_801505CC=5,fn_80293088=0 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=0,0x92100090=1,0x92100114=0,0x92100038=0x41200000 PPC_RET=fn_801505CC=5,fn_80293088=1 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=1,0x92100090=0,0x92100114=0x3f800000,0x92100038=0x41200000 PPC_RET=fn_801505CC=5,fn_80293088=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=0,0x92100090=1,0x92100114=0x3f800000,0x92100038=0xc1200000 PPC_RET=fn_801505CC=0xfffffffe,fn_80293088=1 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=0,0x92100090=0,0x92100114=0x3f800000,0x92100038=0xc1200000 PPC_RET=fn_801505CC=0xfffffffe,fn_80293088=1 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0x41200000,0x9210008c=0,0x92100090=1,0x92100114=0,0x92100038=0x41200000 PPC_RET=fn_801505CC=5,fn_80293088=0 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=0,0x92100090=0,0x92100114=0,0x92100038=0x41200000 PPC_RET=fn_801505CC=0xfffffffe,fn_80293088=1 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=1,0x92100090=1,0x92100114=0x3f800000,0x92100038=0xc1200000 PPC_RET=fn_801505CC=0xfffffffe,fn_80293088=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0x41200000,0x9210008c=1,0x92100090=1,0x92100114=0x3f800000,0x92100038=0xc1200000 PPC_RET=fn_801505CC=0xfffffffe,fn_80293088=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0x41200000,0x9210008c=0,0x92100090=1,0x92100114=0x3f800000,0x92100038=0x41200000 PPC_RET=fn_801505CC=0xffffffff,fn_80293088=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0x41200000,0x9210008c=0,0x92100090=1,0x92100114=0x3f800000,0x92100038=0x41200000 PPC_RET=fn_801505CC=0xffffffff,fn_80293088=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=0,0x92100090=1,0x92100114=0,0x92100038=0x41200000 PPC_RET=fn_801505CC=0xffffffff,fn_80293088=0 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0x41200000,0x9210008c=1,0x92100090=1,0x92100114=0,0x92100038=0x41200000 PPC_RET=fn_801505CC=0xfffffffe,fn_80293088=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=0,0x92100090=0,0x92100114=0x3f800000,0x92100038=0x41200000 PPC_RET=fn_801505CC=0xffffffff,fn_80293088=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=0,0x92100090=0,0x92100114=0,0x92100038=0x41200000 PPC_RET=fn_801505CC=0xffffffff,fn_80293088=1 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0x41200000,0x9210008c=1,0x92100090=1,0x92100114=0x3f800000,0x92100038=0x41200000 PPC_RET=fn_801505CC=0xfffffffe,fn_80293088=1 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0x41200000,0x9210008c=0,0x92100090=1,0x92100114=0x3f800000,0x92100038=0x41200000 PPC_RET=fn_801505CC=0xfffffffe,fn_80293088=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=1,0x92100090=0,0x92100114=0,0x92100038=0xc1200000 PPC_RET=fn_801505CC=0xffffffff,fn_80293088=0 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0x41200000,0x9210008c=0,0x92100090=1,0x92100114=0,0x92100038=0xc1200000 PPC_RET=fn_801505CC=0xfffffffe,fn_80293088=0 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0x41200000,0x9210008c=0,0x92100090=1,0x92100114=0x3f800000,0x92100038=0xc1200000 PPC_RET=fn_801505CC=0xffffffff,fn_80293088=1 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=0,0x92100090=0,0x92100114=0x3f800000,0x92100038=0xc1200000 PPC_RET=fn_801505CC=0xfffffffe,fn_80293088=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92100000,0x92100068=0xc1200000,0x9210008c=1,0x92100090=1,0x92100114=0x3f800000,0x92100038=0x41200000 PPC_RET=fn_801505CC=5,fn_80293088=0 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff: vstk=0
// ppcdiff-plain: off the stubbed virtual (owner+0x3c4, slot 1) does not fill its 4-float output record, so each side would read its own stale stack; the frame is zeroed on both sides instead
// ppcdiff-run: PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80363C54[];
extern F32 lbl_80363C58[];
extern F32 lbl_80363C5C[];
extern F32 lbl_80363C60[];
extern F32 lbl_80363C64[];
extern F32 lbl_80363C68[];
extern F32 lbl_80406F70;
extern F32 lbl_80406F68;
extern char lbl_80363C20[];
extern char lbl_80363C2C[];
extern char lbl_80363C38[];
extern char lbl_80363C44[];
extern char lbl_803D5340[];
extern GP(char) lbl_80404EDC;
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80405948;
extern GP(char) lbl_804060DC;
void fn_8011BDD8(char*, int);
void fn_8011BC54(char*, int, int, float);
void fn_8005559C(char*, int, int, float);
float fn_8018C020(float);
float fn_8018C24C(float, float);
float fn_802DD1A8(char*, int);
int fn_801505CC(char*, Vec3f*);
void fn_80088880(char*, int, Vec3f*);
void fn_801C0BFC(char*, Vec3f*, int);
void fn_802FC390(char*, int, int, Vec3f*, char*);
void fn_802FC2FC(char*, int, Vec3f*);
void fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
int fn_80293088(char*, char*, int, int, int, int, int, int, int);
void fn_80294D88(unsigned h, float f);   // r3 = the emitter handle (PORT proto_asm 2026-10-06)
void fn_801CA6EC(char*, int, int, char*, int);
}
struct Pv { char pad[4]; VS1(a) virtual void s1(char*); };
struct Pq { char pad[4]; VS5(a) virtual void s5(); };

static inline float Ang(float x, float z) {
    float zero = lbl_80363C58[0];
    if (z == zero) {
        if (x == zero) return zero;
        if (x > zero) return lbl_80406F68 * lbl_80363C64[0];
        return -lbl_80406F68 * lbl_80363C64[0];
    }
    return fn_8018C24C(x, z);
}

// Enter the tongue-latch/swing state: clear the transient fields, release the two world links
// (+0x5bf8 table flags 0x80), derive the facing from the body's forward (or up) vector and its
// pitch (+0x58c), query the swing anchors (+0x5ac, +0x5c4), run the anchor search
// (fn_801505CC) and spawn the matching effect/sound, then select the active controller (+0xb4).
extern "C" char* fn_8014E160(char* p) {
    F(S32, p, 0x57c) = 1;
    F(S32, p, 0x5b4) = 0;
    char* w = F(GP(char), F(GP(char), p, 0), 0x5bf8);
    int a = F(S32, w, 0x1b0);
    if (F(U32, F(GP(char), w, 0x1a4), a * 0xd0) & 0x80) fn_8011BDD8(w, 0);
    w = F(GP(char), F(GP(char), p, 0), 0x5bf8);
    int b = F(S32, w, 0x1b8);
    if (F(U32, F(GP(char), w, 0x1a4), b * 0xd0) & 0x80) fn_8011BC54(w, b, 0, lbl_80363C54[0]);
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, lbl_80363C58[0]);
    char* me = F(GP(char), p, 0);
    Mtx33* M = &F(Mtx33, me, 0x40);
    Vec3f fwd(M->m[6], M->m[7], M->m[8]);
    Vec3f v = fwd;
    if (!(v.y <= lbl_80363C5C[0])) {
        F(F32, p, 0x58c) = -lbl_80406F70;
        fwd = Vec3f(M->m[3], M->m[4], M->m[5]);
        v = fwd;
        Vec3f n(-v.x, -v.y, -v.z);
        v = n;
    } else if (!(v.y >= lbl_80363C60[0])) {
        F(F32, p, 0x58c) = lbl_80406F70;
        fwd = Vec3f(M->m[3], M->m[4], M->m[5]);
        v = fwd;
    } else {
        F(F32, p, 0x58c) = fn_8018C020(-v.y);
    }
    float ang = Ang(v.x, v.z);
    F(F32, F(GP(char), p, 0), 0x36c) = ang;
    F(F32, F(GP(char), p, 0), 0x78) = lbl_80363C58[0];
    F(S32, p, 0x560) = 2;
    ((Pv*)F(GP(char), F(GP(char), p, 0), 0x3d0))->s1(p + 0x5ac);
    int s560 = F(S32, p, 0x560);
    int ok = 0;
    if (s560 == 2) ok = 1;
    else if (s560 == 3) {
        float d = F(F32, p, 0x5ac) - F(F32, F(GP(char), p, 0), 0x350);
        if (!(d >= F(F32, F(GP(char), p, 8), 0xc))) ok = 1;
    }
    F(S32, p, 0x5b0) = ok;
    ((Pv*)F(GP(char), F(GP(char), p, 0), 0x3d4))->s1(p + 0x5c4);
    int r4 = F(S32, p, 0x5c4);
    if (r4 != -1) F(F32, p, 0x5c8) = fn_802DD1A8(lbl_80405948, r4);
    float zero = lbl_80363C58[0];
    F(F32, p, 0x56c) = F(F32, p, 0x58c);
    F(F32, p, 0x5c0) = zero;
    F(S32, p, 0x568) = 0;
    F(F32, p, 0x564) = zero;
    F(F32, p, 0x570) = zero;
    F(F32, p, 0x578) = zero;
    F(F32, p, 0x574) = zero;
    F(S32, p, 0x5bc) = 0;
    int r30 = fn_801505CC(p, &fwd);
    if (r30 != -1) {
        me = F(GP(char), p, 0);
        if (!(F(F32, me, 0x68) >= lbl_80363C68[0])) {
            fn_80088880(F(GP(char), lbl_80404F64, 0x38fc), 1, &fwd);
            fn_801C0BFC(lbl_80363C20, &fwd, 0);
            if (r30 == -2) {
                fn_802FC390(lbl_804060DC, 2, -2, &fwd, F(GP(char), p, 0) + 0x64);
                Vec3f tmp = fwd;
                fn_802FC2FC(lbl_804060DC, -2, &tmp);
            } else {
                fn_802FC390(lbl_804060DC, 2, r30, &fwd, F(GP(char), p, 0) + 0x64);
                Vec3f tmp = fwd;
                fn_802FC2FC(lbl_804060DC, r30, &tmp);
            }
        } else {
            fn_8028D774(lbl_80363C2C, &fwd, 0, 0, 0, 0, zero, lbl_80363C54[0], lbl_80363C54[0], lbl_80363C54[0], 0, -1, 0, 0);
            fn_801C0BFC(lbl_80363C38, &fwd, 0);
            if (r30 == -2) {
                fn_802FC390(lbl_804060DC, 1, -2, &fwd, F(GP(char), p, 0) + 0x64);
                Vec3f tmp = fwd;
                fn_802FC2FC(lbl_804060DC, -2, &tmp);
            } else {
                fn_802FC390(lbl_804060DC, 1, r30, &fwd, F(GP(char), p, 0) + 0x64);
                Vec3f tmp = fwd;
                fn_802FC2FC(lbl_804060DC, r30, &tmp);
            }
        }
    }
    me = F(GP(char), p, 0);
    if (!(F(F32, me, 0x68) >= lbl_80363C68[0])) {
        int t = 0;
        if (F(S32, me, 0x8c) == 0) t = 0;
        else if (F(S32, me, 0x90) > 0) t = 0;
        else t = 1;
        if (t == 0) {
            me = F(GP(char), p, 0);
            if (F(F32, me, 0x114) == lbl_80363C58[0]) {
                float x40[4];
                ((Pv*)F(GP(char), F(GP(char), p, 0), 0x3c4))->s1((char*)x40);
                me = F(GP(char), p, 0);
                float k = lbl_80363C54[0];
                float diff = F(F32, me, 0x38) - x40[0];
                if (!(diff <= k)) {
                    int r = fn_80293088(lbl_80363C44, me + 0x34, 0, 0, 0, 0, 0, 0, -1);
                    if (r != 0) fn_80294D88(r, k);
                }
            }
        }
    }
    fn_801CA6EC(lbl_803D5340, 0x200c3, 0, F(GP(char), p, 0), 0);
    if (F(S32, p, 0x5b0) != 0) F(GP(char), p, 0xb4) = p + 0xb8;
    else F(GP(char), p, 0xb4) = p + 0x314;
    F(GP(char), p, 0xb0) = F(GP(char), p, 0xb4);
    ((Pq*)F(GP(char), p, 0xb0))->s5();
    return F(GP(char), p, 0xb0);
}
