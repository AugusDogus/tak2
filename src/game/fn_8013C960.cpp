#include "port/types.h"
extern "C" GP(char) lbl_803A2FDC[];
extern "C" F32 lbl_80361A78[];
extern "C" int Sound__Play3DWithSourceAndVolumePitch(char*, char*, float, float, int);
extern "C" void fn_8013C960(char* p, int i, float a) { char* s = lbl_803A2FDC[i]; if (s) Sound__Play3DWithSourceAndVolumePitch(s, PORT_F(GP(char), p, 0) + 0x34, a, lbl_80361A78[0], 0); }
