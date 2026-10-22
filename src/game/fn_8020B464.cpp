// ppcdiff-run: PPC_POKE=a1+0x80=0x81000000,0x810000fc=0,0x81000100=1,a1+0x370=3
// ppcdiff-run: PPC_ARGS=a2=1,a4=7 PPC_POKE=0x8040576C=1,0x8040570C=0xff,a1+0x378=7
// ppcdiff-run: PPC_ARGS=a2=1,a4=8 PPC_POKE=0x8040576C=1,0x8040570C=0xff,a1+0x378=7
// ppcdiff-run: PPC_ARGS=a2=1,a4=7 PPC_POKE=0x8040576C=1,0x8040570C=0xff,a1+0x378=0
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=0x8040576C=1,0x8040570C=0xff
// ppcdiff-run: PPC_POKE=0x8040576C=0
// ppcdiff-run: PPC_POKE=a1+0x80=0x81000000,0x810000fc=1,a1+0x370=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x81000000,0x810000fc=1,a1+0x370=-1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "port/types.h"
extern "C" {
extern S32 lbl_8040576C, lbl_8040570C;
void fn_801D5E08(void* p, int id, int a, int b, int c);   // r7 = c (PORT proto_asm 2026-10-06)
}
// Clears the cached target (+0x374/+0x378/+0x28) when the event matches it; forwards to the owner (+0x80) when it listens (+0xfc) and the id (+0x370) is valid.
extern "C" void fn_8020B464(char* o, int a, int b, int c)
{
    int g = lbl_8040576C;
    if (g && (a & lbl_8040570C) == g) {
        int t = PORT_F(S32, o, 0x378);
        if (t && c == t) {
            PORT_F(S32, o, 0x374) = 0;
            PORT_F(S32, o, 0x28) = 0;
            PORT_F(S32, o, 0x378) = 0;
        }
    }
    char* p = PORT_F(GP(char), o, 0x80);
    if (PORT_F(S32, p, 0xfc)) {
        int id = PORT_F(S32, o, 0x370);
        if (id >= 0) fn_801D5E08(p, id, a, b, c);
    }
}
