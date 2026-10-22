// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern const F32 lbl_8035A170[];
extern const F32 lbl_8035A174[];
extern const F32 lbl_8035A178[];
extern const F32 lbl_8035A17C[];
extern const F32 lbl_803D5278[];
extern const F32 lbl_803D613C[];
extern S32 lbl_803D6A94;
extern S32 lbl_80405F88;
extern GP(char) lbl_80404F64;
extern char lbl_80399440[];
extern char lbl_8035A158[];
extern char lbl_8035485C[];
void fn_801E4F90(char*);
int fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
void fn_8009C0C0(char*);
void fn_8023AF58(char*, float);
void fn_8020B34C(char*);
void fn_8020B5C8(char*, int);
void fn_802523D0(char*);
void fn_801E2870(char*, int);
void fn_8009B50C(char*);
void fn_80206BCC(char*, float);
void fn_8009C20C(char*);
void fn_8009BA50(char*, int);
float fn_801CDFCC(S32*, float, float);
void fn_801E3D78(char*, int);
void fn_801C0BFC(char*, Vec3f*, int);
}
struct Ob { char pad[0x30]; VS8(a) VS3(b) virtual void s11(int); VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS2(h) virtual int s54(); };

// Per-frame timers of a hurt/stunned actor: +0x634 (flash end), +0x640 (stun), +0x60c, +0x630,
// +0x638 (idle sound countdown), the follow target release (+0x618 within +0x61c), the
// stop-velocity reset and the sparkle spawned when +0x58c becomes positive.
extern "C" void fn_8009A8D8(char* p) {
    fn_801E4F90(p);
    float t = F(F32, p, 0x634);
    if (!(t <= lbl_8035A170[0])) {
        float t2 = t - lbl_803D5278[0];
        F(F32, p, 0x634) = t2;
        if (!(t2 > lbl_8035A170[0])) {
            char* a = F(GP(char), p, 0x5dc);
            if (a != 0 && F(GP(char), a, 0x10) != 0 && F(U8, F(GP(char), a, 0x10), 0) != 0)
                fn_8028D774(F(GP(char), a, 0x10), &F(Vec3f, p, 0x34), 0, 0, 0, 0, lbl_8035A170[0], lbl_8035A174[0], lbl_8035A174[0], lbl_8035A174[0], 0, -1, 0, 0);
            if (F(S32, p, 0x63c) != 0) fn_8009C0C0(p);
            fn_8023AF58(p, lbl_8035A170[0]);
        }
    }
    float f31 = lbl_8035A170[0];
    float s = F(F32, p, 0x640);
    if (s != f31) {
        float s2 = s - lbl_803D5278[0];
        F(F32, p, 0x640) = s2;
        if (!(s2 <= f31)) {
            if (F(S32, p, 0x24c) == 0) {
                F(S32, p, 0x250) = 0;
                fn_8020B34C(p);
            }
        } else {
            F(F32, p, 0x640) = f31;
            ((Ob*)p)->s11(0);
            fn_8020B5C8(p, 0);
            fn_802523D0(p);
            fn_801E2870(p, 0);
            if (F(U32, F(GP(char), p, 0x5dc), 8) & 0x2000) fn_8009B50C(p);
            if (F(U32, F(GP(char), p, 0x5dc), 8) & 0x1000000) {
                fn_80206BCC(p, f31);
                fn_8020B5C8(p, 1);
            }
            char* b = F(GP(char), F(GP(char), p, 0x5dc), 0x10);
            if (b != 0 && F(U8, b, 0) != 0)
                fn_8028D774(b, &F(Vec3f, p, 0x34), 0, 0, 0, 0, f31, lbl_8035A174[0], lbl_8035A174[0], lbl_8035A174[0], 0, -1, 0, 0);
            if (F(S32, F(GP(char), p, 0x5dc), 4) == 1) {
                int idx = F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4);
                if (!(F(U32, lbl_80399440 + 0x20, idx * 0x34) & 0x80)) fn_8009C20C(p);
            }
        }
    }
    if (F(S32, p, 0x250) == 0) return;
    if (F(S32, p, 0x608) != 0) {
        float v = F(F32, p, 0x60c);
        if (!(v > lbl_8035A170[0])) fn_8009BA50(p, 0);
        else F(F32, p, 0x60c) = v - lbl_803D5278[0];
    }
    float v630 = F(F32, p, 0x630);
    if (!(v630 <= lbl_8035A170[0])) F(F32, p, 0x630) = v630 - lbl_803D5278[0];
    float v638 = F(F32, p, 0x638);
    if (!(v638 <= lbl_8035A170[0])) {
        float n = v638 - lbl_803D5278[0];
        F(F32, p, 0x638) = n;
        if (!(n > lbl_8035A170[0])) {
            if (F(U16, F(GP(char), p, 0x80), 2) & 1) {
                F(F32, p, 0x638) = F(F32, p, 0x634) * lbl_8035A178[0];
                ((Ob*)p)->s11(0);
            } else {
                F(F32, p, 0x638) = fn_801CDFCC(&lbl_80405F88, lbl_8035A17C[0], lbl_8035A178[0]);
                ((Ob*)p)->s11(1);
            }
        }
    }
    char* tg = F(GP(char), p, 0x618);
    if (tg != 0) {
        Vec3f d = F(Vec3f, p, 0x34) - F(Vec3f, tg, 0x34);
        float len = d.Length();
        if (!(len <= F(F32, p, 0x61c))) {
            F(S32, p, 0x618) = 0;
            F(S32, p, 0x374) = 0;
            F(S32, p, 0x28) = 0;
            F(S32, p, 0x378) = 0;
        }
    }
    int go = 0;
    if (F(S32, p, 0x5fc) != 0) go = 1;
    else if (F(S32, p, 0x500) != 0) {
        Vec3f v = F(Vec3f, p, 0x64);
        if ((v * v).Ref().Sum() == lbl_8035A170[0]) go = 1;
    }
    if (go) {
        F(Vec3f, p, 0x64) = *(Vec3f*)lbl_803D613C;
        if (!(F(U32, F(GP(char), p, 0x5dc), 8) & 0x200)) fn_801E3D78(p, 1);
        if (F(S32, p, 0x618) == 0) {
            F(S32, p, 0x378) = 0;
            F(S32, p, 0x374) = 0;
            F(S32, p, 0x28) = 0;
        }
    }
    if ((F(U32, F(GP(char), p, 0x5dc), 8) & 0x2000) && F(S32, p, 0x608) == 0) {
        if (F(S32, p, 0x248) != 0) {
            float r = fn_801CDFCC(&lbl_80405F88, lbl_8035A170[0], lbl_8035A174[0]);
            F(F32, p, 0x610) = F(F32, p, 0x610) + r;
            fn_8009B50C(p);
        }
        if (F(S32, F(GP(char), F(GP(char), p, 0x80), 0x94), 0xc) == lbl_803D6A94) {
            F(F32, p, 0x610) = F(F32, p, 0x610) + lbl_803D5278[0];
            fn_8009B50C(p);
        }
    }
    if (((Ob*)p)->s54() != 0) return;
    if (F(U32, F(GP(char), p, 0x5dc), 8) & 0x200000) return;
    float c = F(F32, p, 0x58c);
    if (!(c <= lbl_8035A170[0])) {
        if (F(F32, p, 0x614) == lbl_8035A170[0]) {
            Vec3f* pos = &F(Vec3f, p, 0x34);
            fn_8028D774(lbl_8035A158, pos, 0, 0, 0, 0, lbl_8035A170[0], lbl_8035A174[0], lbl_8035A174[0], lbl_8035A174[0], 0, -1, 0, 0);
            fn_801C0BFC(lbl_8035485C, pos, 0);
        }
    }
    F(F32, p, 0x614) = F(F32, p, 0x58c);
}
