#include "port/types.h"
struct O { char a[0xd4]; F32 fd4, fd8, fdc; };
extern "C" void fn_802E1DCC(O* o, float a, float b, float c) { o->fd4 = a; o->fd8 = b; o->fdc = c; }
