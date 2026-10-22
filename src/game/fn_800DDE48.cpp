#include "port/types.h"
extern "C" char lbl_80367B58[];
extern "C" char lbl_80367B38[];
extern "C" char lbl_80367A68[];
extern "C" char lbl_80367C00[];
extern "C" void fn_801C0E70(char*);
extern "C" void fn_80092C0C(char*, int);
extern "C" void fn_800DDE48(char* p, int f) { int h = PORT_F(S32, p, 0x8ac); PORT_F(GP(char), p, 0x190) = lbl_80367B58; PORT_F(GP(char), p, 0x1ac) = lbl_80367B38; PORT_F(GP(char), p, 0x4ac) = lbl_80367A68; PORT_F(GP(char), p, 0x30) = lbl_80367C00; if (h) { fn_801C0E70(p + 0x8ac); PORT_F(S32, p, 0x8ac) = 0; } fn_80092C0C(p, f); }
