#include "port/types.h"
extern "C" char* fn_800863A8(char*, int);
extern "C" void fn_80086178(char*, char*, char*, int, int);
extern "C" char* fn_80093AB0(char* r, char* p) { fn_80086178(r, fn_800863A8(p + 0x5cc, 1), p, PORT_F(S32, p, 0x77c), 0); return r; }
