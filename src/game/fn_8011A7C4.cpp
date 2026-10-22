#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Entry { S32 a, b, c; };
extern "C" {
extern Entry lbl_80377D44[30];           // default entries
extern const F32 lbl_80360060[];       // 0.0
}
// Reset: copy the 30 default entries (+0x18), clear state.
extern "C" void fn_8011A7C4(char* o)
{
    Entry* d = (Entry*)(o + 0x18);
    for (int i = 0; i < 30; i++) d[i] = lbl_80377D44[i];
    F(int, o, 0x214) = 0;
    F(int, o, 0x1b0) = 0;
    F(int, o, 0x1b8) = 0;
    F(int, o, 0x1bc) = 0;
    F(int, o, 0x208) = 0;
    F(int, o, 0x1c8) = 0;
    F(int, o, 0x1cc) = 1;
    F(int, o, 0x1d0) = 0;
    F(int, o, 0x1d4) = 1;
    F(int, o, 0x1e0) = 1;
    F(int, o, 0x218) = 1;
    F(int, o, 0x1e4) = 0;
    F(int, o, 4) = 0;
    F(int, o, 8) = 0;
    F(float, o, 0x10) = lbl_80360060[0];
    F(float, o, 0x14) = lbl_80360060[0];
    F(float, o, 0xc) = lbl_80360060[0];
    F(int, o, 0x1c4) = 0;
    F(int, o, 0x210) = 0;
}
