#include "port/types.h"
extern "C" int MemFree(char*);
extern "C" void fn_80306C44(char* p, int f) { if (PORT_F(GP(char), p, 0x14)) MemFree(PORT_F(GP(char), p, 0x14)); if (f & 1) delete p; }
