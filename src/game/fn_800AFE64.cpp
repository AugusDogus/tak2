#include "port/types.h"
extern "C" char* fn_800AFFF4(char*, float);
extern "C" char* fn_800AFE64(char* p) { return fn_800AFFF4(p, PORT_F(F32, p, 0x5c)); }
