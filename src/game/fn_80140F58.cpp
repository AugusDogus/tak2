#include "port/types.h"
extern "C" GP(char) lbl_8040513C;
extern "C" char* fn_80149DD0(char*, int, int);
extern "C" int fn_80140F58(char* p, int b) { char* r = fn_80149DD0(lbl_8040513C, PORT_F(S32, PORT_F(GP(char), p, 0), 0x14), b); if (r) return PORT_F(S32, r, 0x24); return 0; }
