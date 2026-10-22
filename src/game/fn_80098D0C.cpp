#include "port/types.h"
extern "C" GP(char) lbl_80404F64;
extern "C" GP(char) lbl_80404EDC;
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" int fn_80054E80(char*, char*, char*, int);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_80098D0C(char* p, int i) { S32 o1, o2; char* a = fn_802AB73C(p, i, &o1); char* b = fn_802AB73C(p, i, &o2); fn_802AB564(p, i, fn_80054E80(lbl_80404EDC + 0x15c, a, b, PORT_F(S32, PORT_F(GP(char), lbl_80404F64, 0x3a0), 4))); if (o1 && a) delete[] a; if (o2 && b) delete[] b; }
