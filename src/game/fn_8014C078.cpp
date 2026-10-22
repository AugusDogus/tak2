#include "port/types.h"
#include "math/vec.h"
extern "C" S32 lbl_80405F88;
extern "C" float fn_801CDFCC(S32*, float, float);
extern "C" void fn_8014C078(char* p) { float l = ((Vec3f*)(PORT_F(GP(char), p, 0) + 0x64))->Length(); char* c = PORT_F(GP(char), p, 0x18c); float r, b; if (l > PORT_F(F32, c, 0x30)) { float a = PORT_F(F32, c, 0x2c); r = fn_801CDFCC(&lbl_80405F88, -a, a); b = PORT_F(F32, PORT_F(GP(char), p, 0x18c), 0x28); } else { float a = PORT_F(F32, c, 0x24); r = fn_801CDFCC(&lbl_80405F88, -a, a); b = PORT_F(F32, PORT_F(GP(char), p, 0x18c), 0x20); } PORT_F(F32, p, 0x108) = b + r; }
