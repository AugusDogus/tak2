#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3 { F32 x, y, z; V3 operator=(const V3& o) { float a = o.x, b = o.y, c = o.z; x = a; y = b; z = c; return *this; } };
struct V2 { F32 x, y; V2() {} V2(float ax, float ay) { x = ax; y = ay; } };
extern "C" {
extern GP(char) gSurfaces;
int CSurfaceTable_FindType(char*, int, int);
}
// Initialise from the definition record (copies its parameters; resolves the effect name).
extern "C" void fn_80080664(char* o, char* d)
{
    F(int, o, 0x4c) = F(unsigned short, d, 0);
    F(V3, o, 0x50) = F(V3, d, 4);
    F(float, o, 0x5c) = F(float, d, 0x10);
    F(int, o, 0x60) = F(int, d, 0x14);
    F(V3, o, 0x64) = F(V3, d, 0x18);
    F(float, o, 0xe0) = F(float, d, 0x98);
    F(float, o, 0x70) = F(float, d, 0x40);
    F(int, o, 0x74) = CSurfaceTable_FindType(gSurfaces, F(int, d, 0x44), -1);
    F(float, o, 0x78) = F(float, d, 0x48);
    F(float, o, 0x7c) = F(float, d, 0x4c);
    F(float, o, 0x80) = F(float, d, 0x50);
    F(float, o, 0x84) = F(float, d, 0x54);
    F(V2, o, 0x88) = V2(F(float, d, 0x24), F(float, d, 0x28));
    F(int, o, 0x90) = F(int, d, 0x2c);
    F(int, o, 0x94) = F(int, d, 0x58);
    F(int, o, 0x98) = F(int, d, 0x5c);
    F(float, o, 0x9c) = F(float, d, 0x60);
    F(int, o, 0xa0) = F(int, d, 0x64);
    F(int, o, 0xa4) = F(int, d, 0x68);
    F(int, o, 0xa8) = F(int, d, 0x6c);
    F(int, o, 0xac) = F(int, d, 0x70);
    F(int, o, 0xb0) = F(int, d, 0x74);
    F(int, o, 0xb4) = F(int, d, 0x78);
    F(int, o, 0xb8) = F(int, d, 0x7c);
    F(int, o, 0xbc) = F(int, d, 0x80);
    F(int, o, 0xc0) = F(int, d, 0x84);
    F(int, o, 0xc4) = F(int, d, 0x88);
    F(int, o, 0xc8) = F(int, d, 0x8c);
    F(int, o, 0xcc) = F(int, d, 0x90);
    F(int, o, 0xd0) = F(int, d, 0x94);
    F(float, o, 0xd4) = F(float, d, 0x98);
    F(char*, o, 0xdc) = d;
}
