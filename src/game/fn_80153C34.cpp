#include "port/types.h"
extern "C" F32 lbl_80364174[];
extern "C" int fn_80153C80(char*, int);
extern "C" int fn_80153C34(char* p, int v) { if (v == PORT_F(S32, p, 0x10) && PORT_F(F32, p, 0x14) != lbl_80364174[0]) return 0; return fn_80153C80(p, v); }
