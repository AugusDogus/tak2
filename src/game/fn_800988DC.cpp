#include "port/types.h"
struct A { S32 v[1]; S32& operator[](int i) { return v[i]; } };
extern "C" char* fn_802AB650(char*, int);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_800988DC(char* p, int i) { char* t = fn_802AB650(p, i); int k = (int)fn_802AB650(p, i); fn_802AB564(p, i, (*PORT_F(GP(A), t, 0))[k]); }
