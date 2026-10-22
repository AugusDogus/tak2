#include "port/types.h"
struct E { S32 a; S32 b; F32 c; };
extern "C" E lbl_80377EB8[];
extern "C" S32 lbl_80405114[];
extern "C" S32 lbl_80376758[];
extern "C" F32 lbl_80360090[]; extern "C" F32 lbl_80360094[];
extern "C" void fn_8004FD88(char*, int, int, U32, int, int);
extern "C" void fn_8004FADC(char*, int, int, U32, int);
extern "C" void fn_8011ACC8(char* p, int i) { char* g = PORT_F(GP(char), p, 0x21c); fn_8004FD88(g, PORT_F(S32, g, 0x60fc), lbl_80377EB8[i].b, (U32)lbl_80377EB8[i].c, lbl_80405114[i], 0); g = PORT_F(GP(char), p, 0x21c); fn_8004FADC(g, PORT_F(S32, g, 0x60fc), lbl_80376758[0], (U32)PORT_F(F32, p, 0x3c), 1); PORT_F(F32, p, 0x10) = lbl_80360090[0]; PORT_F(F32, p, 0x1dc) = lbl_80360094[0]; PORT_F(S32, p, 0x1d4) = i; }
