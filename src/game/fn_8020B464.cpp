#include "port/types.h"
extern "C" {
extern S32 lbl_8040576C, lbl_8040570C;
void AnimScript__CallActorLabel(void* p, int id, int a, int b, int c);   // r7 = c (PORT proto_asm 2026-10-06)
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
        if (id >= 0) AnimScript__CallActorLabel(p, id, a, b, c);
    }
}
