// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920000d4=1,0x920000d8=1,0x920000dc=0,0x920000e0=2,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0,0x9210032c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=2 PPC_POKE=0x920000d4=0,0x920000d8=0,0x920000dc=1,0x920000e0=2,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0x92300000,0x9210032c=10
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=2 PPC_POKE=0x920000d4=0,0x920000d8=0,0x920000dc=1,0x920000e0=2,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0,0x9210032c=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920000d4=2,0x920000d8=2,0x920000dc=1,0x920000e0=0,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0x92300000,0x9210032c=10,0x92000014=0x92400000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=3 PPC_POKE=0x920000d4=1,0x920000d8=1,0x920000dc=0,0x920000e0=2,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0x92300000,0x9210032c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0 PPC_POKE=0x920000d4=1,0x920000d8=0,0x920000dc=1,0x920000e0=2,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0,0x9210032c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920000d4=2,0x920000d8=2,0x920000dc=1,0x920000e0=0,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0,0x9210032c=0,0x92000014=0,0x92000018=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920000d4=2,0x920000d8=2,0x920000dc=1,0x920000e0=0,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0x92300000,0x9210032c=0,0x9210021c=0x3f000000,0x92100220=0x3f800000,0x92300010=0x92500000,0x9250000c=11
// ppcdiff-plain: off the history list at +0xd8 is scanned for the index or the 0x11 sentinel (random memory never ends); the runs set it
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_80376308[];              // model table (0x1c bytes per entry)
void fn_801187FC(char*, int, int, int, int, int);   // start a move
void fn_801197A8(char*);
void fn_8011A3AC(char* s, int idx);      // load model idx
char* fn_8023AEF8(char* o, char* n);     // set the object's model
void fn_802A5B6C(char* a, int i, char* b, int j);
void fn_802B742C(void*, int);            // set animation frame
}
static inline S32 Trunc(float f)
{
    if ((*(unsigned*)&f & 0x7fffffffu) > 0x7f800000u)
        return (S32)0x80000000;
    if (f >= 2147483648.0f)
        return 0x7fffffff;
    if (f <= -2147483648.0f)
        return (S32)0x80000000;
    return (S32)f;
}
// Switch the player's model to `idx` (s: player at +0, models in 0xc-byte entries from +8, current +0xd4,
// most-recently-used list +0xd8 ending in 0x11): unless the current one is 2 the switch move 0x2100 starts; the
// model is loaded on demand (0 is returned if that fails); the list is rotated so idx comes first, each moved model
// being linked to the new one; leaving model 0 in state 0xa clears flag 0x200 of the old model's +0x104; the model
// is installed with its table value (+0x1cc) and its +0x10 entry (+0xa0), and the health animation, if any, is set
// to the frame matching health / maximum. The player's display is refreshed; returns 1.
extern "C" int fn_8011A0B8(char* s, int idx)
{
    if (idx != F(S32, s, 0xd4)) {
        if (F(S32, s, 0xd4) != 2) fn_801187FC(F(GP(char), s, 0), 0x2100, 1, 1, 0, 1);
        if (F(S32, s, 8 + idx * 0xc) == 0) fn_8011A3AC(s, idx);
        if (F(GP(char), s, 0xc + idx * 0xc) == 0) return 0;
        S32 n = 0;
        while (F(S32, s, 0xd8 + n * 4) != idx && F(S32, s, 0xd8 + n * 4) != 0x11) n++;
        for (S32 k = n - 1; k >= 0; k--) {
            S32 v = F(S32, s, 0xd8 + k * 4);
            F(S32, s, 0xd8 + (k + 1) * 4) = v;
            fn_802A5B6C(F(GP(char), s, 0xc + idx * 0xc), 0, F(GP(char), s, 0xc + v * 0xc), 0);
        }
        if (F(S32, s, 0xd4) == 0 && F(S32, F(GP(char), s, 0), 0x32c) == 0xa) {
            char* m = F(GP(char), F(GP(char), s, 0), 0x80);
            F(U32, m, 0x104) = F(U32, m, 0x104) & ~0x200u;
        }
        F(S32, s, 0xd8) = idx;
        fn_8023AEF8(F(GP(char), s, 0), F(GP(char), s, 0xc + idx * 0xc));
        F(S32, F(GP(char), s, 0), 0x1cc) = F(S32, lbl_80376308 + 0x18, idx * 0x1c);
        F(U32, F(GP(char), s, 0), 0xa0) = F(U32, s, 0x10 + idx * 0xc);
        F(S32, s, 0xd4) = idx;
        char* a = F(GP(char), F(GP(char), F(GP(char), s, 0), 0x80), 0x90);
        if (a != 0) {
            F(S16, a, 0xa) = -1;
            char* pl = F(GP(char), s, 0);
            float ratio = F(F32, pl, 0x21c) / F(F32, pl, 0x220);
            a = F(GP(char), F(GP(char), pl, 0x80), 0x90);
            U32 last = F(U32, F(GP(char), a, 0x10), 0xc) - 1;
            fn_802B742C(a, Trunc(ratio * (float)last) & 0xffff);
        }
    }
    fn_801197A8(F(GP(char), s, 0));
    return 1;
}
