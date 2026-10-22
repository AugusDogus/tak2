#include "port/types.h"
struct A { S32 v[1]; S32& operator[](int i) { return v[i]; } };
extern "C" char* fn_802AB650(char*, int);
extern "C" void fn_80098934(char* p, int i) { char* t = fn_802AB650(p, i); int k = (int)fn_802AB650(p, i); int v = (int)fn_802AB650(p, i); (*PORT_F(GP(A), t, 0))[k] = v; }
