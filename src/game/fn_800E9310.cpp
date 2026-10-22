#include "port/types.h"
extern "C" GP(char) lbl_80405780;
extern "C" int fn_80257444(char*, char*, int, int);
extern "C" int fn_800E9310(char* p) { int r = fn_80257444(lbl_80405780, p + 0x1c, PORT_F(S32, p, 0x30), 0x14); PORT_F(S32, p, 0x30) = r; return r; }
