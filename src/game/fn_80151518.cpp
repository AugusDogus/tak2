#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" int fn_800A95C8(char*, V3*, F32*, F32*, F32*);
extern "C" void fn_80130AD8(char*, V3*, float, float, float);
extern "C" void fn_80135FC0(char*, float);
extern "C" void fn_80151518(char* p, float dt) { if (!PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824) && PORT_F(GP(char), p, 0x130)) { V3 v; F32 pad, a, b, c; if (fn_800A95C8(PORT_F(GP(char), p, 0x130), &v, &a, &b, &c)) fn_80130AD8(PORT_F(GP(char), p, 0xf0), &v, a, b, c); } fn_80135FC0(PORT_F(GP(char), p, 0xf0), dt); }
