#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3 { S32 x, y, z; };
struct V4 { S32 x, y, z, w; };
struct Blk { S32 w[23]; };
extern "C" void fn_802B16C0(void*, void*);  // out a1=1
extern "C" char* fn_802B139C(char* d, char* s)
{
    F(int, d, 0) = F(int, s, 0);
    F(int, d, 4) = F(int, s, 4);
    F(int, d, 8) = F(int, s, 8);
    fn_802B16C0(d + 0xc, s + 0xc);
    F(float, d, 0x284) = F(float, s, 0x284);
    F(float, d, 0x288) = F(float, s, 0x288);
    F(float, d, 0x28c) = F(float, s, 0x28c);
    F(float, d, 0x290) = F(float, s, 0x290);
    F(float, d, 0x294) = F(float, s, 0x294);
    F(float, d, 0x298) = F(float, s, 0x298);
    F(float, d, 0x29c) = F(float, s, 0x29c);
    F(float, d, 0x2a0) = F(float, s, 0x2a0);
    F(float, d, 0x2a4) = F(float, s, 0x2a4);
    F(float, d, 0x2a8) = F(float, s, 0x2a8);
    F(float, d, 0x2ac) = F(float, s, 0x2ac);
    F(float, d, 0x2b0) = F(float, s, 0x2b0);
    F(float, d, 0x2b4) = F(float, s, 0x2b4);
    F(float, d, 0x2b8) = F(float, s, 0x2b8);
    F(float, d, 0x2bc) = F(float, s, 0x2bc);
    F(float, d, 0x2c0) = F(float, s, 0x2c0);
    F(V3, d, 0x2c4) = F(V3, s, 0x2c4);
    F(int, d, 0x2d0) = F(int, s, 0x2d0);
    F(int, d, 0x2d4) = F(int, s, 0x2d4);
    F(int, d, 0x2d8) = F(int, s, 0x2d8);
    F(int, d, 0x2dc) = F(int, s, 0x2dc);
    for (int i = 0; i < 5; i++)
        F(int, d, 0x2e0 + i * 4) = F(int, s, 0x2e0 + i * 4);
    for (int i = 0; i < 5; i++)
        F(int, d, 0x2f4 + i * 4) = F(int, s, 0x2f4 + i * 4);
    for (int i = 0; i < 5; i++)
        F(float, d, 0x308 + i * 4) = F(float, s, 0x308 + i * 4);
    F(int, d, 0x31c) = F(int, s, 0x31c);
    F(unsigned short, d, 0x320) = F(unsigned short, s, 0x320);
    F(int, d, 0x324) = F(int, s, 0x324);
    F(int, d, 0x328) = F(int, s, 0x328);
    F(V4, d, 0x32c) = F(V4, s, 0x32c);
    F(int, d, 0x33c) = F(int, s, 0x33c);
    F(int, d, 0x340) = F(int, s, 0x340);
    F(int, d, 0x344) = F(int, s, 0x344);
    F(int, d, 0x348) = F(int, s, 0x348);
    F(Blk, d, 0x34c) = F(Blk, s, 0x34c);
    return d;
}
