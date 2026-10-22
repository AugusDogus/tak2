#include "port/types.h"
struct E { S32 a; S32 b; F32 c; };
extern "C" E lbl_80377EAC[];
extern "C" S32 lbl_80405110[];
extern "C" S32 lbl_80376758[];
extern "C" F32 lbl_803600A8[]; extern "C" F32 lbl_803600AC[];
extern "C" void fn_8004FD88(char*, int, int, U32, int, int);
extern "C" void fn_8004FADC(char*, int, int, U32, int);
extern "C" void fn_8011AE4C(char* p, int i) { char* g = PORT_F(GP(char), p, 0x21c); fn_8004FD88(g, PORT_F(S32, g, 0x60fc), lbl_80377EAC[i].b, (U32)lbl_80377EAC[i].c, lbl_80405110[i], 0); g = PORT_F(GP(char), p, 0x21c); fn_8004FADC(g, PORT_F(S32, g, 0x60fc), lbl_80376758[0], (U32)PORT_F(F32, p, 0x3c), 1); PORT_F(F32, p, 0x10) = lbl_803600A8[0]; PORT_F(F32, p, 0x1d8) = lbl_803600AC[0]; PORT_F(S32, p, 0x1d0) = i; }
