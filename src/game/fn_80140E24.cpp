#include "port/types.h"
extern "C" GP(char) lbl_8040513C;
extern "C" F32 lbl_80362E9C[];
extern "C" char* fn_80149DD0(char*, int, int);
extern "C" float fn_80140E24(char* p, int b, int c) { if (!c) return PORT_F(F32, PORT_F(GP(char), p, 4), 0xc); char* r = fn_80149DD0(lbl_8040513C, PORT_F(S32, PORT_F(GP(char), p, 0), 0x14), b); if (r) return PORT_F(F32, r, 0x14); return lbl_80362E9C[0]; }
