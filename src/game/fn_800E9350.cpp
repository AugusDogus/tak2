#include "port/types.h"
struct S { S32 a, b, c; U16 d; };
extern "C" S lbl_8035DF74[];
extern "C" GP(char) lbl_80405780;
extern "C" void* memset();
extern "C" int fn_80257444(char*, char*, int, int);
extern "C" int fn_800E9350(char* p) { char buf[0x14]; *(S*)buf = lbl_8035DF74[0]; memset(buf + 0xe, 0, 6); int r = fn_80257444(lbl_80405780, buf, PORT_F(S32, p, 0x34), 0x14); PORT_F(S32, p, 0x34) = r; return r; }
