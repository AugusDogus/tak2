#include "port/types.h"
extern "C" char* fn_801775F8(char*);
extern "C" char* fn_80177A9C(char* p) { char* r = fn_801775F8(p + 8); return r + ((((unsigned)r ^ 0xf) + 1) & 0xf); }
