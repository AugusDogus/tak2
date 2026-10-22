#include "port/types.h"
extern "C" F32 lbl_80364168[];
extern "C" F32 lbl_8036416C[];
extern "C" F32 lbl_803D5278[];
extern "C" char lbl_80364158[];
extern "C" char lbl_80354C38[];
extern "C" void fn_801C9E8C(char*, char*, int, float);
extern "C" char* fn_80293088(char*, char*, int, int, int, int, int, int, int);
extern "C" void fn_80153A68(char* p) { float z = lbl_80364168[0]; if (PORT_F(F32, p, 0x18) > z) { float t = PORT_F(F32, p, 0x18) - lbl_803D5278[0]; PORT_F(F32, p, 0x18) = t; if (!(t > z)) fn_801C9E8C(PORT_F(GP(char), p, 0) + 0x6394, lbl_80364158, 1, lbl_8036416C[0]); } float z2 = lbl_80364168[0]; if (PORT_F(F32, p, 0x44) > z2 && PORT_F(S32, p, 8) < 0) { float t = PORT_F(F32, p, 0x44) - lbl_803D5278[0]; PORT_F(F32, p, 0x44) = t; if (!(t > z2)) PORT_F(GP(char), p, 0x40) = fn_80293088(lbl_80354C38, p + 0x48, 0, 0, 0, 0, 0, 0, -1); } }
