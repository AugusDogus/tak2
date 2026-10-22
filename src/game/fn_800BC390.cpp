#include "port/types.h"
extern "C" void fn_800DA868(char*, int, int, int);
extern "C" void fn_800B65C8(char*, int);
extern "C" void fn_800BC390(char* p) { char* q = PORT_F(GP(char), p, 0xa7c); if (q) fn_800DA868(q, 2, 3, 1); fn_800B65C8(p, 7); }
