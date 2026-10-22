#include "port/types.h"
extern "C" int fn_802AB650(char*, int);
extern "C" void fn_802AB564(char*, int, int);
struct A { S32 v[1]; S32& operator[](int i) { return v[i]; } };
extern "C" void fn_800985E0(char* p, int i) { int v = fn_802AB650(p, i); char* t = PORT_PTR(char, fn_802AB650(p, i)); int f = 0; for (int k = 0; k < PORT_F(S32, t, 4); k++) if (v == (*PORT_F(GP(A), t, 0))[k]) { f = 1; break; } fn_802AB564(p, i, f); }
