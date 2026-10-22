#include "port/types.h"
extern "C" GP(char) lbl_80404F64;
extern "C" GP(char) lbl_80404EDC;
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" int fn_802AB650(char*, int);
extern "C" int fn_80054F4C(char*, char*, char*, int, int);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_80098DC0(char* p, int i) { S32 o1, o2; char* a = fn_802AB73C(p, i, &o1); char* b = fn_802AB73C(p, i, &o2); int k = fn_802AB650(p, i); fn_802AB564(p, i, fn_80054F4C(lbl_80404EDC + 0x15c, a, b, PORT_F(S32, PORT_F(GP(char), lbl_80404F64, 0x3a0), 4), k)); if (o1 && a) delete[] a; if (o2 && b) delete[] b; }
