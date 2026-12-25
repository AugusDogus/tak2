#include "port/types.h"
extern "C" int Emitter__IsActive(char*);
extern "C" int Emitter__Deactivate(char*);
extern "C" int fn_800EA53C(char* p) { if (PORT_F(GP(char), p, 0x234) && Emitter__IsActive(PORT_F(GP(char), p, 0x234))) Emitter__Deactivate(PORT_F(GP(char), p, 0x234)); }
