#include "port/types.h"
struct L { GP(GP(char)) data; S32 n; };
extern "C" L lbl_803C6098[];
extern "C" int fn_800E1A1C(void) { int c = 0; for (int i = 0; i < lbl_803C6098[0].n; i++) if (PORT_F(S32, lbl_803C6098[0].data[i], 0x9a4)) c++; return c; }
