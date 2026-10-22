#include "port/types.h"
extern "C" const F32 lbl_803D5278[];
extern "C" const F32 lbl_80364A88[];
extern "C" F32 lbl_80364A8C[];
extern "C" F32 lbl_80364A90[];
extern "C" F32 lbl_80364A94[];
extern "C" S32 lbl_80405F88;
extern "C" void fn_8015C52C(char*, int);
extern "C" float fn_801CDFCC(S32*, float, float);
extern "C" void fn_80136478(char*);
extern "C" void fn_8015BD70(char* p) { if (PORT_F(S32, p, 0x120) && PORT_F(S32, p, 0x124)) { PORT_F(F32, p, 0x4cc) -= lbl_803D5278[0]; if (!(PORT_F(F32, p, 0x4cc) > lbl_80364A88[0])) { fn_8015C52C(p, 0); PORT_F(F32, p, 0x4cc) = fn_801CDFCC(&lbl_80405F88, lbl_80364A8C[0], lbl_80364A90[0]); if (PORT_F(S16, PORT_F(GP(char), PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0xf0), 0xa) == 0x6600) PORT_F(F32, p, 0x4cc) = lbl_80364A94[0]; } } fn_80136478(PORT_F(GP(char), p, 0xf0)); }
