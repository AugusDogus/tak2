#include "port/types.h"
extern "C" char* fn_802AB650(char*, int);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_800985A0(char* p, int b) { fn_802AB564(p, b, PORT_F(S32, fn_802AB650(p, b), 4)); }
