#include "math/plain_calls.h"
#include "port/types.h"
extern "C" U32 lbl_803C5DCC[];
extern "C" F32 lbl_80361A40[];
extern "C" const F32 lbl_80361A44[];
extern "C" void fn_800A9624(char*, F32*, F32*);
extern "C" float sqrtf(float);
extern "C" void fn_8013C610(char* p) { char* o = PORT_F(GP(char), p, 0x285c); if (!o || (PORT_F(U32, o, 0) & lbl_803C5DCC[1]) != lbl_803C5DCC[0]) return; F32 a, b; fn_800A9624(o, &a, &b); char* g = PORT_F(GP(char), p, 0); F32* v = (F32*)(p + 0x2844); float z = lbl_80361A40[0]; float disc = b * b - (PORT_F(F32, g, 0x2d4) + PORT_F(F32, g, 0x2d4)) * (v[1] - a); if (!(disc < z)) { if (!(PORT_F(F32, g, 0x68) < z)) PORT_F(F32, PORT_F(GP(char), p, 0), 0x68) = sqrtf(disc); else PORT_F(F32, PORT_F(GP(char), p, 0), 0x68) = -sqrtf(disc); } else { PORT_F(F32, g, 0x68) = z; v[1] = v[1] + b * (b * lbl_80361A44[0]) / PORT_F(F32, PORT_F(GP(char), p, 0), 0x2d4); } }
