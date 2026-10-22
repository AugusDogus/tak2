#include "port/types.h"
extern "C" F32 lbl_803631EC[];
extern "C" F32 lbl_803631F0[];
extern "C" F32 lbl_803631F4[];
extern "C" char lbl_8035D40C[];
extern "C" void fn_80145D90(char*);
extern "C" void fn_80115880(char*, float);
extern "C" void fn_80115E5C(char*, char*, float);
extern "C" void fn_80145568(char* p, int x, int y, int k, float a, float b) { char* q = PORT_F(GP(char), p, 0); if (PORT_F(S32, q, 0x210) > 2) return; switch (k) { case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 0x44: break; default: return; } if (!(PORT_F(F32, q, 0x21c) - b > lbl_803631EC[0])) { PORT_F(F32, p, 0x74) = lbl_803631F0[0]; fn_80145D90(p + 0xe4); } else { fn_80115880(q, -b); fn_80115E5C(PORT_F(GP(char), p, 0), lbl_8035D40C, lbl_803631F4[0]); } }
