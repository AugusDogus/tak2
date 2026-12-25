#include "port/types.h"
extern "C" int Emitter__IsActive(char*);
extern "C" int Emitter__Activate(char*);
extern "C" int fn_800EA4F4(char* p) { if (PORT_F(GP(char), p, 0x234) && !Emitter__IsActive(PORT_F(GP(char), p, 0x234))) Emitter__Activate(PORT_F(GP(char), p, 0x234)); }
