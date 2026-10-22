// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
struct E { F32 a, b, c, d, e; };
extern "C" E lbl_803A2BEC[];
extern "C" GP(char) lbl_803A2F88[];
extern "C" GP(char) lbl_803A2F34[];
extern "C" F32 lbl_80361A70[];
extern "C" F32 lbl_80361A74[];
extern "C" void fn_801C0C2C(char*, char*, int, float, float);
extern "C" void fn_8013C8CC(char* p, int i) { char* s; float f; if (PORT_F(F32, p, 0x27f8) >= lbl_80361A70[0]) { f = lbl_803A2BEC[i].c; s = lbl_803A2F88[i]; } else { f = lbl_803A2BEC[i].b; s = lbl_803A2F34[i]; } if (s) fn_801C0C2C(s, PORT_F(GP(char), p, 0) + 0x34, 0, f, lbl_80361A74[0]); }
