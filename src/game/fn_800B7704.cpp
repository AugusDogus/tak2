#include "port/types.h"
extern "C" F32 lbl_8035BFB8[];
extern "C" void fn_800B65C8(char*, int);
extern "C" int fn_800B7704(char* p) { PORT_F(F32, p, 0x830) = lbl_8035BFB8[0]; fn_800B65C8(p, 5); return 1; }
