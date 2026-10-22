#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" int fn_8005383C(char*, char*);
extern "C" int fn_80054E80(char*, char*, char*, int);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_80098E84(char* p, int i) { S32 o1, o2, o3; char* a = fn_802AB73C(p, i, &o1); char* b = fn_802AB73C(p, i, &o2); char* c = fn_802AB73C(p, i, &o3); char* g = lbl_80404EDC; fn_802AB564(p, i, fn_80054E80(g + 0x15c, a, b, fn_8005383C(g, c))); if (o1 && a) delete[] a; if (o2 && b) delete[] b; if (o3 && c) delete[] c; }
