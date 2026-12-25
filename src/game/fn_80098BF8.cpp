#include "port/types.h"
extern "C" F32* ts_PopInt(char*, int);
extern "C" void NamedPoint__Resolve(char* p, int i) { F32* d = ts_PopInt(p, i); F32* s = ts_PopInt(p, i); if (s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; } }
