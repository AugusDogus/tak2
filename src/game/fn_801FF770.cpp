#include "port/types.h"
struct V3 { F32 x, y, z; };
struct V4 { F32 x, y, z, w; };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_801FF768(char* o);
extern "C" int fn_801FF770(char* o, char* b, int save)
{
    if (save) {
        F(float, b, 0x0) = F(float, o, 0x1c);
        F(float, b, 0x4) = F(float, o, 0x20);
        F(float, b, 0x8) = F(float, o, 0x24);
        F(float, b, 0xc) = F(float, o, 0x28);
        F(float, b, 0x10) = F(float, o, 0x2c);
        F(float, b, 0x14) = F(float, o, 0x30);
        F(float, b, 0x18) = F(float, o, 0x34);
        F(V3, b, 0x1c) = F(V3, o, 0x38);
        F(V3, b, 0x28) = F(V3, o, 0x44);
        F(V4, b, 0x34) = F(V4, o, 0x50);
        F(float, b, 0x44) = F(float, o, 0x64);
        F(float, b, 0x48) = F(float, o, 0x68);
        F(float, b, 0x4c) = F(float, o, 0x6c);
        F(float, b, 0x50) = F(float, o, 0x70);
        F(int, b, 0x54) = F(int, o, 0x74);
        F(int, b, 0x58) = F(int, o, 0x78);
        F(int, b, 0x5c) = F(int, o, 0x7c);
        F(int, b, 0x60) = F(int, o, 0x80);
        F(int, b, 0x64) = F(int, o, 0x84);
        F(int, b, 0x68) = F(int, o, 0x88);
        F(int, b, 0x6c) = F(int, o, 0x8c);
        F(int, b, 0x70) = F(int, o, 0x90);
        F(int, b, 0x74) = F(int, o, 0x9c);
    } else {
        F(float, o, 0x1c) = F(float, b, 0x0);
        F(float, o, 0x20) = F(float, b, 0x4);
        F(float, o, 0x24) = F(float, b, 0x8);
        F(float, o, 0x28) = F(float, b, 0xc);
        F(float, o, 0x2c) = F(float, b, 0x10);
        F(float, o, 0x30) = F(float, b, 0x14);
        F(float, o, 0x34) = F(float, b, 0x18);
        F(V3, o, 0x38) = F(V3, b, 0x1c);
        F(V3, o, 0x44) = F(V3, b, 0x28);
        F(V4, o, 0x50) = F(V4, b, 0x34);
        F(float, o, 0x64) = F(float, b, 0x44);
        F(float, o, 0x68) = F(float, b, 0x48);
        F(float, o, 0x6c) = F(float, b, 0x4c);
        F(float, o, 0x70) = F(float, b, 0x50);
        F(int, o, 0x74) = F(int, b, 0x54);
        F(int, o, 0x78) = F(int, b, 0x58);
        F(int, o, 0x7c) = F(int, b, 0x5c);
        F(int, o, 0x80) = F(int, b, 0x60);
        F(int, o, 0x84) = F(int, b, 0x64);
        F(int, o, 0x88) = F(int, b, 0x68);
        F(int, o, 0x8c) = F(int, b, 0x6c);
        F(int, o, 0x90) = F(int, b, 0x70);
        F(int, o, 0x9c) = F(int, b, 0x74);
    }
    return fn_801FF768(o);
}
