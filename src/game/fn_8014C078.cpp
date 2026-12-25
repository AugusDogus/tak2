#include "port/types.h"
#include "math/vec.h"
extern "C" S32 lbl_80405F88;
extern "C" float RandRange(S32*, float, float);
extern "C" void fn_8014C078(char* p) { float l = ((Vec3f*)(PORT_F(GP(char), p, 0) + 0x64))->Length(); char* c = PORT_F(GP(char), p, 0x18c); float r, b; if (l > PORT_F(F32, c, 0x30)) { float a = PORT_F(F32, c, 0x2c); r = RandRange(&lbl_80405F88, -a, a); b = PORT_F(F32, PORT_F(GP(char), p, 0x18c), 0x28); } else { float a = PORT_F(F32, c, 0x24); r = RandRange(&lbl_80405F88, -a, a); b = PORT_F(F32, PORT_F(GP(char), p, 0x18c), 0x20); } PORT_F(F32, p, 0x108) = b + r; }
