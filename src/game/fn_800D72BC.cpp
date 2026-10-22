// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=0,a2+0x78=4,a2+0xe8=17
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=4,a2+0x78=2,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=0,a2+0x78=2,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=1,a2+0x78=2,a2+0xe8=16
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=1,a2+0x78=4,a2+0xe8=16
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=0,a2+0x78=2,a2+0xe8=17
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=1,a2+0x78=4,a2+0xe8=16
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=11,a2+0x78=4,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=0,a2+0x78=0,a2+0xe8=17
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=1,a2+0x78=2,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=1,a2+0x78=4,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=0,a2+0x78=4,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=0,a2+0x78=4,a2+0xe8=17
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=11,a2+0x78=0,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=4,a2+0x78=4,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=1,a2+0x78=0,a2+0xe8=17
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=10,a2+0x78=0,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=11,a2+0x78=2,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=1,a2+0x78=4,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=10,a2+0x78=4,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=4,a2+0x78=2,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=1,a2+0x78=4,a2+0xe8=17
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=0,a2+0x78=0,a2+0xe8=16
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=1,a2+0x78=2,a2+0xe8=17
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x824=0xb
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x824=1
#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void fn_80190DEC(char* dst, char* src);
int fn_800D7278();
int fn_80093B94(char* o, char* p, int save);
int fn_800D7280(char*);
void fn_800D7C30(char* o, char* v, float f);       // in a2=3
void fn_8025145C(char*, int);
int fn_80251500(char*, const char*);
void fn_80251C28(char*);
int fn_80251C44(char*, const char*, float* v);    // in a3=3
void fn_80206BCC(char*, float);
int fn_8025265C(char*);
void fn_80252418(char*);
int fn_800D43A8(char*, float);
void fn_800D34A0(char*);
void fn_8027734C(char*, int);
void fn_802523D0(char*);
void fn_800D7AF4(char*, float, float, float, float);
void fn_800B65C8(char*, int);
extern char lbl_8035C034[], lbl_8035C040[], lbl_8035C04C[], lbl_80350034[], lbl_80354E40[], lbl_80350028[], lbl_8034B96C[], lbl_8035C058[], lbl_8035BE4C[];
extern const F32 lbl_8035D300[], lbl_8035D304[], lbl_8035D308[], lbl_8035D30C[], lbl_8035D310[], lbl_8035D314[], lbl_8035D318[], lbl_8035D31C[], lbl_8035D320[];
}
struct V3 { F32 x, y, z; };
struct Ch {
    char pad[0x30];
    virtual void v0(); VS8(a) VS8(b) VS8(c) VS8(d) VS4(e)
    virtual void SetMode(int);           // slot 37
};
static inline void Cp(char* d, const char* s, int n) {   // word copy
    for (int i = 0; i < n; i += 4) F(int, d, i) = F(int, s, i);
}

// Character state snapshot: save (flag != 0) copies the animation/physics block of the character o (+0x824.., +0x928, +0x978,
// +0xa20..) into the buffer s; restore (flag == 0) copies it back, re-registers the bone sets for the club state (o[0x824] == 1) and
// resumes the per-state behaviour (o[0x898] == 4 / 2), then lets fn_800D7AF4 re-apply the landing state.
extern "C" void fn_800D72BC(char* o, char* s, int flag) {
    if (flag) {
        F(float, s, 0) = F(float, o, 0x7e8);
        Cp(s + 4, o + 0x824, 0xe4);
        F(int, s, 0xe4) = 0; F(int, s, 0xbc) = 0; F(int, s, 0xc0) = 0; F(int, s, 0xc8) = 0; F(int, s, 0xcc) = 0; F(int, s, 0xc4) = 0; F(int, s, 0xd0) = 0;
        if (F(int, o, 0x824) == 0xb) F(int, s, 0x74) = F(int, o, 0x894);
        else F(int, s, 0x74) = 0;
        F(int, s, 0x84) = 0; F(int, s, 0x80) = 0; F(int, s, 0x7c) = 0;
        Cp(s + 0x168, o + 0xa38, 0x40);
        Cp(s + 0x150, o + 0xa20, 0x18);
        Cp(s + 0xe8, o + 0x928, 0x50);
        Cp(s + 0x138, o + 0x978, 0x18);
        Cp(s + 0x1a8, o + 0xa84, 0xc);
        Cp(s + 0x1b4, o + 0xa90, 0xc);
        F(int, s, 0x1d0) = F(int, o, 0xac0);
        F(int, s, 0x1d4) = F(int, o, 0xac4);
        F(float, s, 0x1c0) = F(float, o, 0xaa8);
        Cp(s + 0x1c4, o + 0xa9c, 0xc);
        fn_80190DEC(s + 0x1d8, o + 0x7ec);
    } else {
        F(float, o, 0x7e8) = F(float, s, 0);
        Cp(o + 0x824, s + 4, 0xe4);
        Cp(o + 0xa38, s + 0x168, 0x40);
        Cp(o + 0xa20, s + 0x150, 0x18);
        Cp(o + 0x928, s + 0xe8, 0x50);
        Cp(o + 0x978, s + 0x138, 0x18);
        Cp(o + 0xa84, s + 0x1a8, 0xc);
        Cp(o + 0xa90, s + 0x1b4, 0xc);
        F(int, o, 0xac0) = F(int, s, 0x1d0);
        F(int, o, 0xac4) = F(int, s, 0x1d4);
        float f = F(float, s, 0x1c0);
        F(float, o, 0xaa8) = f;
        fn_800D7C30(o, s + 0x1c4, f);
        fn_80190DEC(o + 0x7ec, s + 0x1d8);
        if (F(int, o, 0x824) == 1) {
            fn_8025145C(o, 9);
            fn_80251500(o, lbl_8035C034);
            fn_80251500(o, lbl_8035C040);
            fn_80251500(o, lbl_8035C04C);
            fn_80251500(o, lbl_80350034);
            fn_80251500(o, lbl_80354E40);
            fn_80251500(o, lbl_80350028);
            fn_80251500(o, lbl_8034B96C);
            fn_80251500(o, lbl_8035C058);
            fn_80251500(o, lbl_8035BE4C);
            fn_80251C28(o);
            PORT_TEMP0(V3, v);
            v.x = lbl_8035D300[0]; v.z = v.x; v.y = v.x;
            fn_80251C44(o, lbl_8034B96C, &v.x);
            v.x = lbl_8035D304[0]; v.z = v.x; v.y = v.x;
            fn_80251C44(o, lbl_8035BE4C, &v.x);
            ((Ch*)o)->SetMode(1);
        }
        if (F(int, o, 0x898) == 4) {
            fn_80206BCC(o, lbl_8035D308[0]);
            if (fn_8025265C(o)) fn_80252418(o);
            if (F(int, o, 0x824) == 4) {
                if (fn_800D43A8(o, lbl_8035D30C[0]) <= 9) fn_800D34A0(o);
            }
            if (F(int, o, 0x824) == 0xa) {
                if (fn_800D43A8(o, lbl_8035D30C[0]) <= 4) fn_800D34A0(o);
            }
        } else if (F(int, o, 0x898) == 2) {
            fn_80206BCC(o, lbl_8035D310[0]);
            fn_8027734C(F(char*, o, 0x80), 1);
            if (!fn_8025265C(o)) fn_802523D0(o);
        }
    }
    int n = fn_800D7278();
    fn_80093B94(o, s + n, flag);
    if (!flag) {
        int st = F(int, o, 0x824);
        if (st == 0 && (F(int, o, 0x928) == 0x10 || F(int, o, 0x928) == 0x11)) {
            float a = lbl_8035D300[0];
            fn_800D7AF4(o, a, lbl_8035D314[0], a, lbl_8035D318[0]);
            F(float, o, 0x534) = lbl_8035D31C[0];
            F(float, o, 0x830) = lbl_8035D320[0];
            Cp(o + 0x34, o + 0xa84, 0xc);
            fn_800B65C8(o, 1);
        } else if (st == 1) {
            if (F(int, o, 0x928) == 0x10) fn_800B65C8(o, 1);
        }
    }
    fn_800D7280(o);
}
