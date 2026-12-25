#include "port/types.h"
extern "C" F32 lbl_8035BEF0[];
extern "C" void CMover_MoveForward(char*, float);
extern "C" void fn_80205B5C(char*, float, float, float);
extern "C" void fn_802062BC(char*, float, float, float);
extern "C" void fn_800B6840(char* p) { if (PORT_F(S32, p, 0xa20) && PORT_F(F32, p, 0xa2c) != lbl_8035BEF0[0]) CMover_MoveForward(p, PORT_F(F32, p, 0xa2c)); if (PORT_F(S32, p, 0xa24)) { if (PORT_F(S32, p, 0xa28)) fn_80205B5C(p, PORT_F(F32, p, 0xa30), PORT_F(F32, p, 0xa34), lbl_8035BEF0[0]); else fn_802062BC(p, PORT_F(F32, p, 0xa30), PORT_F(F32, p, 0xa34), lbl_8035BEF0[0]); PORT_F(S32, p, 0xa24) = 0; } }
