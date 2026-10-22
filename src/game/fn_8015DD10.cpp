// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_POKE=a1+0x1c4=0
// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_POKE=a1+0x1c4=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a2=0 PPC_POKE=a1+0x1c4=0x40000001
// ppcdiff-run: --sane PPC_ARGS=a2=0 PPC_POKE=a1+0x1c4=0x80000001
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char* lbl_8040572C;               // camera table (0xe0 bytes per player)
void fn_800FE714(void*, int, float, float);
void fn_800FE834(char*, int, float);
void fn_800FE91C(void*, int, float);
char* fn_8021467C(void*, int);           // camera mode object by id
}
// Switches the close-up camera tuning of a player state (s; owner at +0) on or off (flag 0x40000000 of +0x1c4).
// On: the follow mode's (0xa) three settings (+0x160, +0x164, +0x168) are saved in +0x19c.. and replaced by -5 and
// 3. Off: they are restored. The player's camera record (+0x84) is held at 1 during the change.
extern "C" void fn_8015DD10(char* s, int on)
{
    if (on != 0) {
        if (F(U32, s, 0x1c4) & 0x40000000) return;
        F(S32, lbl_8040572C + F(S32, F(GP(char), s, 0), 0x60fc) * 0xe0, 0x84) = 1;
        char* m = fn_8021467C(F(GP(char), F(GP(char), s, 0), 0x5bc4) + 0x70, 0xa);
        F(F32, s, 0x19c) = F(F32, m, 0x160);
        F(F32, s, 0x1a0) = F(F32, m, 0x164);
        F(F32, s, 0x1a4) = F(F32, m, 0x168);
        fn_800FE714(m, 0, -5.0f, 3.38999991291338e+38f);
        fn_800FE834(m, 0, 3.0f);
        F(S32, lbl_8040572C + F(S32, F(GP(char), s, 0), 0x60fc) * 0xe0, 0x84) = 0;
        F(U32, s, 0x1c4) |= 0x40000000;
    } else {
        if ((F(U32, s, 0x1c4) & 0x40000000) == 0) return;
        F(S32, lbl_8040572C + F(S32, F(GP(char), s, 0), 0x60fc) * 0xe0, 0x84) = 1;
        char* m = fn_8021467C(F(GP(char), F(GP(char), s, 0), 0x5bc4) + 0x70, 0xa);
        fn_800FE714(m, 0, F(F32, s, 0x19c), 3.38999991291338e+38f);
        fn_800FE834(m, 0, F(F32, s, 0x1a0));
        fn_800FE91C(m, 0, F(F32, s, 0x1a4));
        F(S32, lbl_8040572C + F(S32, F(GP(char), s, 0), 0x60fc) * 0xe0, 0x84) = 0;
        F(U32, s, 0x1c4) &= ~0x40000000u;
    }
}
