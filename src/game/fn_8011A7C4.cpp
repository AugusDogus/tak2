#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Entry { S32 a, b, c; };
extern "C" {
extern Entry lbl_80377D44[30];           // default entries
}
// Reset: copy the 30 default entries (+0x18), clear state.
extern "C" void fn_8011A7C4(char* o)
{
    Entry* d = (Entry*)(o + 0x18);
    for (int i = 0; i < 30; i++) d[i] = lbl_80377D44[i];
    F(S32, o, 0x1b0) = 0;
    F(S32, o, 0x1b8) = 0;
    F(S32, o, 0x1bc) = 0;
    F(S32, o, 0x208) = 0;
    F(S32, o, 0x1c8) = 0;
    F(S32, o, 0x1cc) = 1;
    F(S32, o, 0x1d0) = 0;
    F(S32, o, 0x1d4) = 1;
    F(S32, o, 0x1e0) = 1;
    F(S32, o, 0x1e4) = 0;
    F(S32, o, 0x4) = 0;
    F(S32, o, 0x8) = 0;
    F(F32, o, 0x10) = 0.0f;
    F(F32, o, 0x14) = 0.0f;
    F(S32, o, 0x1c4) = 0;
    F(S32, o, 0x210) = 0;
    F(S32, o, 0x218) = 1;
    F(S32, o, 0x214) = 0;
    F(F32, o, 0xc) = 0.0f;
}
