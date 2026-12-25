#include "port/types.h"
extern "C" GP(char) gSurfaces;
extern "C" int fn_80257444(char*, char*, int, int);
extern "C" int fn_800E9350(char* p) { char buf[0x14] = "Undercarriage"; return PORT_F(S32, p, 0x34) = fn_80257444(gSurfaces, buf, PORT_F(S32, p, 0x34), 0x14); }
