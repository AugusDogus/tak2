#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_80362F88[];
extern "C" F32 lbl_80362F8C[];
extern "C" F32 lbl_80362F90[];
extern "C" F32 lbl_80362F94[];
extern "C" const F32 lbl_80406F8C;
extern "C" void fn_80142464(void);
extern "C" void fn_801B74A0(Vec3f*, F32*, float, float);
extern "C" GP(char)* fn_801BBF5C(void (*)(void), int, int, int, int, int, int);
extern "C" void fn_801420D4(char* p) { PORT_F(U32, p, 0x134) = (PORT_F(U32, p, 0x134) & ~1) | 0x10; float k = lbl_80362F88[0]; Vec3f v(k, k, k); F32 o[4]; fn_801B74A0(&v, o, PORT_F(F32, PORT_F(GP(char), p, 0), 0x36c) * lbl_80406F8C, lbl_80362F8C[0]); PORT_F(F32, PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x6364), 0x534) = lbl_80362F90[0]; PORT_F(S32, PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x6364), 0x4f4) = 0; GP(char)* r = fn_801BBF5C(fn_80142464, 0, 0x1b000004, 1, 0x1000, 0xc0, 0); PORT_F(GP(char), *r, 0) = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x6364); PORT_F(F32, *r, 4) = o[0]; PORT_F(F32, *r, 8) = lbl_80362F94[0]; PORT_F(F32, *r, 0xc) = o[2]; }
