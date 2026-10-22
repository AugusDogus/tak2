// ppcdiff-run: PPC_POKE=a1+0x7c=0
// ppcdiff-run: PPC_POKE=a1+0x7c=0x92100000,a1+0x64=0x00030000,a1+0x6c=0x00030000
// ppcdiff-run: PPC_POKE=a1+0x7c=0x92100000,a1+0x64=0x00030000,a1+0x6c=0x00010000,a1+0x68=4,0x92100414=6,0x92100448=0x92200000
// ppcdiff-run: PPC_POKE=a1+0x7c=0x92100000,a1+0x64=0x00010000,a1+0x6c=0x00030000,a1+0x68=1,0x92100414=3,0x92100448=0x92200000
// ppcdiff-run: PPC_POKE=a1+0x7c=0x92100000,a1+0x64=0x00050000,a1+0x6c=0x00010000,a1+0x68=1,0x92100414=3,0x92100448=0x92200000
// ppcdiff-run: PPC_POKE=a1+0x7c=0x92100000,a1+0x64=0xffff0000,a1+0x6c=0x00010000,a1+0x68=0,0x92100414=2,0x92100448=0x92200000
// ppcdiff-run: PPC_POKE=a1+0x7c=0x92100000,a1+0x64=0x00020000,a1+0x6c=0x00010000,a1+0x68=9,0x92100414=0,0x92100448=0x92200000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern U32 lbl_80407060;                 // "hidden" flag bit of a model part
}
// Model part table of the vehicle: vehicle+0x40c holds the count (+8) and the 0x6c-byte records (+0x3c).
static inline U32 PartFlags(char* veh, int i)
{
    char* t = veh + 0x40c;
    if (i >= 0 && i < F(S32, t, 8))
        return F(U32, F(GP(char), t, 0x3c) + i * 0x6c, 4);
    return 0;
}
static inline void SetPartFlags(char* veh, int i, U32 v)
{
    char* t = veh + 0x40c;
    if (i >= 0 && i < F(S32, t, 8))
        F(U32, F(GP(char), t, 0x3c) + i * 0x6c, 4) = v;
}
static inline void SetPartLength(char* veh, int i, float len)
{
    char* t = veh + 0x40c;
    if (i >= 0 && i < F(S32, t, 8)) {
        volatile float l = len;
        F(F32, F(GP(char), t, 0x3c) + i * 0x6c, 0x54) = 1.0f / l;
    }
}
// Shows the first n parts (n = s+0x64, a short) of the driven vehicle's model (s+0x7c) and hides the rest, when n
// changed since last time (s+0x6c): parts 1..n-1 lose the hidden bit and get unit length; parts n.. get the bit, the
// part s+0x68 among them stretched to 20.
extern "C" void fn_801435F0(char* s)
{
    if (F(GP(char), s, 0x7c) == 0)
        return;
    int n = F(S16, s, 0x64);
    if (n == F(S16, s, 0x6c))
        return;
    F(U16, s, 0x6c) = F(U16, s, 0x64);
    for (int i = 1; i < F(S16, s, 0x64); i++) {
        U32 fl = PartFlags(F(GP(char), s, 0x7c), i);
        SetPartFlags(F(GP(char), s, 0x7c), i, fl & ~lbl_80407060);
        SetPartLength(F(GP(char), s, 0x7c), i, 1.0f);
    }
    char* veh = F(GP(char), s, 0x7c);
    for (int i = F(S16, s, 0x64); i < F(S32, veh, 0x414); i++) {
        U32 fl = PartFlags(veh, i);
        SetPartFlags(F(GP(char), s, 0x7c), i, fl | lbl_80407060);
        if (i == F(S32, s, 0x68))
            SetPartLength(F(GP(char), s, 0x7c), i, 20.0f);
        else
            SetPartLength(F(GP(char), s, 0x7c), i, 1.0f);
        veh = F(GP(char), s, 0x7c);
    }
}
