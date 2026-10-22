#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" int fn_802AB650(char*, int);
extern "C" int fn_8005383C(char*, char*);
extern "C" void fn_80054EBC(char*, char*, char*, int, int);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_80098F70(char* p, int i) { S32 o1, o2, o3; char* a = fn_802AB73C(p, i, &o1); char* b = fn_802AB73C(p, i, &o2); char* c = fn_802AB73C(p, i, &o3); int k = fn_802AB650(p, i); char* g = lbl_80404EDC; fn_80054EBC(g + 0x15c, a, b, fn_8005383C(g, c), k); fn_802AB564(p, i, k); if (o1 && a) delete[] a; if (o2 && b) delete[] b; if (o3 && c) delete[] c; }
