#include "port/types.h"
extern "C" F32* fn_802AB650(char*, int);
extern "C" void fn_80098BF8(char* p, int i) { F32* d = fn_802AB650(p, i); F32* s = fn_802AB650(p, i); if (s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; } }
