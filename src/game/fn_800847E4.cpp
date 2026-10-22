#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3 { F32 x, y, z; V3 operator=(const V3& o) { float a = o.x, b = o.y, c = o.z; x = a; y = b; z = c; return *this; } };
struct Obj { char pad[0x48]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Setup(int); };
// Initialise from the definition record and run the type-specific setup.
extern "C" void fn_800847E4(char* o, char* d)
{
    F(int, o, 0) = F(int, d, 0);
    F(int, o, 4) = F(int, d, 8);
    F(V3, o, 8) = F(V3, d, 0x10);
    F(V3, o, 0x14) = F(V3, d, 0x1c);
    F(V3, o, 0x20) = F(V3, d, 0x28);
    F(float, o, 0x2c) = F(float, d, 0x34);
    F(float, o, 0x30) = F(float, d, 0x38);
    F(float, o, 0x34) = F(float, d, 0x3c);
    F(int, o, 0x38) = F(int, d, 0x40);
    F(float, o, 0x3c) = F(float, d, 0x44);
    F(int, o, 0x40) = F(int, d, 4);
    F(int, o, 0x44) = F(int, d, 0xc);
    ((Obj*)o)->Setup(F(int, d, 0x48));
}
