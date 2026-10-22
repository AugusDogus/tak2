#include "port/types.h"
extern "C" void fn_80210FEC(char*, int);
extern "C" void fn_80101350(char* p, int v) { PORT_F(F32, p, 0x14) = PORT_F(F32, p, 0x180); fn_80210FEC(p, v); }
